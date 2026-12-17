#include "Provider.h"
#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>
#include <sddl.h>
#include <wincred.h>

namespace signature
{
namespace
{
struct Handle
{
    HANDLE value = INVALID_HANDLE_VALUE;
    explicit Handle(HANDLE v = INVALID_HANDLE_VALUE) : value(v) {}
    ~Handle()
    {
        if (value && value != INVALID_HANDLE_VALUE)
            CloseHandle(value);
    }
    Handle(const Handle &) = delete;
};
// Connect and data operations both watch the same cancellation token. Drain pending
// I/O before the stack-owned OVERLAPPED or its event can go out of scope.
DWORD waitForPipe(HANDLE pipe, OVERLAPPED &operation, DWORD timeoutMs,
                  const std::atomic<uint64_t> &cancellation, uint64_t ticket)
{
    const auto start = GetTickCount64();
    DWORD moved = 0;
    for (;;)
    {
        const auto result = WaitForSingleObject(operation.hEvent, 50);
        if (result == WAIT_OBJECT_0)
        {
            require(GetOverlappedResult(pipe, &operation, &moved, FALSE) != 0, "E_IPC",
                    "Companion disconnected");
            return moved;
        }
        const bool cancelled = ticket != cancellation.load();
        if (!cancelled && result == WAIT_TIMEOUT && GetTickCount64() - start < timeoutMs)
            continue;
        CancelIoEx(pipe, &operation);
        GetOverlappedResult(pipe, &operation, &moved, TRUE);
        require(result == WAIT_TIMEOUT, "E_IPC", "Companion pipe wait failed");
        throw Error(cancelled ? "E_CANCELLED" : "E_TIMEOUT",
                    "Provider request stopped. Already submitted calls may still incur cost.");
    }
}

void transfer(HANDLE pipe, void *data, DWORD size, bool write, const std::atomic<uint64_t> &cancellation,
              uint64_t ticket)
{
    auto *bytes = static_cast<uint8_t *>(data);
    DWORD done = 0;
    while (done < size)
    {
        Handle event(CreateEventW(nullptr, TRUE, FALSE, nullptr));
        require(event.value != nullptr, "E_IPC", "Cannot create companion transfer event");
        OVERLAPPED overlapped{};
        overlapped.hEvent = event.value;
        DWORD moved = 0;
        require(ticket == cancellation.load(), "E_CANCELLED", "Provider transfer cancelled");
        auto result = write ? WriteFile(pipe, bytes + done, size - done, &moved, &overlapped)
                            : ReadFile(pipe, bytes + done, size - done, &moved, &overlapped);
        if (!result)
        {
            const auto error = GetLastError();
            require(error == ERROR_IO_PENDING, "E_IPC", "Companion pipe transfer failed");
            moved = waitForPipe(pipe, overlapped, 60000, cancellation, ticket);
        }
        require(moved > 0, "E_IPC", "Companion closed connection");
        done += moved;
    }
}
juce::File companionPath()
{
    HMODULE module = nullptr;
    require(GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                   GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               reinterpret_cast<LPCWSTR>(&requestProviderEdit), &module) != 0,
            "E_COMPANION", "Cannot locate native module");
    wchar_t path[32768]{};
    require(GetModuleFileNameW(module, path, 32768) > 0, "E_COMPANION", "Cannot locate companion");
    return juce::File(String(path)).getSiblingFile("signature-workshop.exe");
}
} // namespace
void storeProviderCredential(const String &key)
{
    require(key.length() >= 16 && key.length() <= 4096 && !key.containsAnyOf("\r\n\t "), "E_CREDENTIAL",
            "Enter a valid API key in the native credential dialog");
    auto bytes = key.toStdString();
    CREDENTIALW credential{};
    credential.Type = CRED_TYPE_GENERIC;
    credential.TargetName = const_cast<wchar_t *>(L"SIGNATURE/OpenAI");
    credential.CredentialBlobSize = DWORD(bytes.size());
    credential.CredentialBlob = reinterpret_cast<LPBYTE>(bytes.data());
    credential.Persist = CRED_PERSIST_LOCAL_MACHINE;
    auto success = CredWriteW(&credential, 0);
    SecureZeroMemory(bytes.data(), bytes.size());
    require(success != 0, "E_CREDENTIAL", "Windows Credential Manager could not store the key");
}
void removeProviderCredential()
{
    require(CredDeleteW(L"SIGNATURE/OpenAI", CRED_TYPE_GENERIC, 0) != 0 || GetLastError() == ERROR_NOT_FOUND,
            "E_CREDENTIAL", "Windows Credential Manager could not remove the key");
}
var requestProviderEdit(const var &input, const std::atomic<uint64_t> &cancellation, uint64_t ticket)
{
    require(ticket == cancellation.load(), "E_CANCELLED", "Provider request cancelled before submission");
    auto executable = companionPath();
    require(executable.existsAsFile(), "E_COMPANION",
            "Build and stage signature-workshop.exe next to the native module");
    auto pipeName = "\\\\.\\pipe\\SIGNATURE-" + juce::Uuid().toString();
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    require(ConvertStringSecurityDescriptorToSecurityDescriptorW(L"D:P(A;;GA;;;OW)", SDDL_REVISION_1,
                                                                 &descriptor, nullptr) != 0,
            "E_IPC", "Cannot create current-owner pipe ACL");
    SECURITY_ATTRIBUTES security{sizeof(SECURITY_ATTRIBUTES), descriptor, FALSE};
    Handle pipe(CreateNamedPipeW(pipeName.toWideCharPointer(),
                                 PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE,
                                 PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS,
                                 1, 65536, 65536, 0, &security));
    LocalFree(descriptor);
    require(pipe.value != INVALID_HANDLE_VALUE, "E_IPC", "Cannot create private companion pipe");
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    auto commandText =
        "\"" + executable.getFullPathName() + "\" \"" + pipeName + "\" " + String(GetCurrentProcessId());
    std::wstring command(commandText.toWideCharPointer());
    require(ticket == cancellation.load(), "E_CANCELLED", "Provider request cancelled before startup");
    require(CreateProcessW(executable.getFullPathName().toWideCharPointer(), command.data(), nullptr, nullptr,
                           FALSE, CREATE_NO_WINDOW, nullptr,
                           executable.getParentDirectory().getFullPathName().toWideCharPointer(), &startup,
                           &process) != 0,
            "E_COMPANION", "Could not launch companion");
    Handle child(process.hProcess), thread(process.hThread);
    try
    {
        Handle event(CreateEventW(nullptr, TRUE, FALSE, nullptr));
        require(event.value != nullptr, "E_IPC", "Cannot create companion connection event");
        OVERLAPPED overlapped{};
        overlapped.hEvent = event.value;
        if (!ConnectNamedPipe(pipe.value, &overlapped))
        {
            auto error = GetLastError();
            require(error == ERROR_IO_PENDING || error == ERROR_PIPE_CONNECTED, "E_IPC",
                    "Companion connection failed");
            if (error == ERROR_IO_PENDING)
                waitForPipe(pipe.value, overlapped, 10000, cancellation, ticket);
        }
        ULONG client = 0;
        require(GetNamedPipeClientProcessId(pipe.value, &client) != 0 && client == process.dwProcessId,
                "E_PEER", "Unexpected process connected to companion pipe");
        std::array<uint8_t, 32> nonce{};
        require(
            BCryptGenRandom(nullptr, nonce.data(), ULONG(nonce.size()), BCRYPT_USE_SYSTEM_PREFERRED_RNG) == 0,
            "E_IPC", "Session authentication unavailable");
        auto token = juce::String::toHexString(nonce.data(), int(nonce.size()), 0);
        auto request = input.clone();
        request.getDynamicObject()->setProperty("protocol", 1);
        request.getDynamicObject()->setProperty("sequence", 1);
        request.getDynamicObject()->setProperty("nonce", token);
        auto encoded = json(request).toStdString();
        DWORD size = DWORD(encoded.size());
        require(size <= 32768, "E_LIMIT", "Provider request too large");
        require(ticket == cancellation.load(), "E_CANCELLED", "Provider request cancelled before submission");
        transfer(pipe.value, &size, 4, true, cancellation, ticket);
        transfer(pipe.value, encoded.data(), size, true, cancellation, ticket);
        DWORD replySize = 0;
        transfer(pipe.value, &replySize, 4, false, cancellation, ticket);
        require(replySize <= 1024 * 1024, "E_LIMIT", "Provider reply exceeds limit");
        std::vector<char> reply(replySize);
        transfer(pipe.value, reply.data(), replySize, false, cancellation, ticket);
        require(ticket == cancellation.load(), "E_CANCELLED", "Provider response cancelled");
        auto response = parseJson(String::fromUTF8(reply.data(), int(replySize)));
        require(text(response, "nonce") == token && integer(response, "sequence") == 1, "E_PEER",
                "Companion response authentication failed");
        require(
            bool(response["ok"]), response["code"].toString(),
            "Provider request failed; no score was accepted. Check credentials, model access or network.");
        return response["data"];
    }
    catch (...)
    {
        CancelIoEx(pipe.value, nullptr);
        TerminateProcess(child.value, 2);
        throw;
    }
}
} // namespace signature
