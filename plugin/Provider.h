#pragma once
#include <signature/Engine.h>
namespace signature
{
void storeProviderCredential(const juce::String &key);
void removeProviderCredential();
var requestProviderEdit(const var &request, const std::atomic<uint64_t> &cancellation, uint64_t ticket);
} // namespace signature
