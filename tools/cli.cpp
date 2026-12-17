#include <iostream>
#include <signature/Engine.h>
using namespace signature;
int main(int argc, char **argv)
{
    try
    {
        require(argc >= 3, "E_USAGE",
                "signature_cli validate SCORE | compose PROMPTS OUTPUT | export SCORE FOLDER "
                "[--approve-tempo-rounding] | rational N D OP N D");
        String command(argv[1]);
        if (command == "rational")
        {
            require(argc == 7, "E_USAGE", "rational N D OP N D");
            Q a(String(argv[2]).getLargeIntValue(), String(argv[3]).getLargeIntValue()),
                b(String(argv[5]).getLargeIntValue(), String(argv[6]).getLargeIntValue());
            String op(argv[4]);
            Q r;
            if (op == "+")
                r = a + b;
            else if (op == "-")
                r = a - b;
            else if (op == "*")
                r = a * b;
            else if (op == "/")
                r = a / b;
            else
                throw Error("E_USAGE", "Unknown operation");
            std::cout << json(r.write()) << '\n';
            return 0;
        }
        auto input = juce::File::getCurrentWorkingDirectory().getChildFile(argv[2]);
        require(input.existsAsFile() && input.getSize() <= 64 * 1024 * 1024, "E_IO",
                "Missing/oversized input");
        auto value = parseJson(input.loadFileAsString());
        if (command == "validate")
        {
            validateScore(value);
            std::cout << "Score valid\n";
        }
        else if (command == "compose")
        {
            require(argc == 4, "E_USAGE", "compose PROMPTS OUTPUT");
            auto p = compile(value);
            auto s = generate(p, value.getProperty("seed", "1").toString());
            s.getDynamicObject()->setProperty("status", "accepted");
            s.getDynamicObject()->setProperty("revision", 1);
            auto out = juce::File::getCurrentWorkingDirectory().getChildFile(argv[3]);
            require(!out.exists(), "E_EXISTS", "Output already exists");
            require(out.replaceWithText(json(s)), "E_IO", "Cannot write score");
            std::cout << json(object({{"score_sha256", digest(s)},
                                      {"parts", s["parts"].size()},
                                      {"duration_q", s["duration_q"]}}))
                      << '\n';
        }
        else if (command == "export")
        {
            require(argc == 4 || argc == 5, "E_USAGE", "export SCORE FOLDER [--approve-tempo-rounding]");
            var selected = array();
            for (auto &p : items(value["parts"]))
                selected.append(p["id"]);
            bool approved = argc == 5 && String(argv[4]) == "--approve-tempo-rounding";
            std::cout << json(exportParts(value,
                                          juce::File::getCurrentWorkingDirectory().getChildFile(argv[3]),
                                          selected, approved))
                      << '\n';
        }
        else
            throw Error("E_USAGE", "Unknown command");
        return 0;
    }
    catch (const Error &e)
    {
        std::cerr << json(object({{"code", e.code}, {"message", String(e.what())}})) << '\n';
        return 2;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return 3;
    }
}
