#include <iostream>
#include <signature/Engine.h>
using namespace signature;
static int checks = 0;
void check(bool v, const char *message)
{
    ++checks;
    if (!v)
        throw std::runtime_error(message);
}
template <class F> void fails(F f, const String &code)
{
    ++checks;
    try
    {
        f();
    }
    catch (const Error &e)
    {
        if (e.code == code)
            return;
        throw;
    }
    throw std::runtime_error("Expected rejection: " + code.toStdString());
}
int main()
{
    try
    {
        check(Q(7, 2) + Q(11, 4) == Q(25, 4), "mixed meter");
        check((Q(7, 2) + Q(11, 4)) * Q(4) == Q(25), "eight alternating bars");
        check(Q(80) * Q(3, 2) == Q(120), "dotted quarter");
        fails([] { Q(1, 0); }, "E_RATIONAL");
        fails([] { Q(1000000000) * Q(1000000000); }, "E_LIMIT");
        fails([] { Q::read(object({{"n", "2"}, {"d", "4"}})); }, "E_RATIONAL");
        auto prompts = object(
            {{"structure", "[Global][Tempo: 112 BPM; beat=quarter][Section: Intro; bars=8][Meter sequence: "
                           "7/8, 11/16; repeat=4][Section: Chorus; bars=4][Meter: 4/4; groups=2+2]"},
             {"style", "Instruments: Kick, Bass, Pad, Lead; Key: D dorian"},
             {"exclude", "Snare"},
             {"seed", "123"}});
        auto plan = compile(prompts);
        check(Q::read(plan["duration_q"]) == Q(41), "plan duration");
        auto score = generate(plan, "123");
        check(score["parts"].size() == 4, "exact roster");
        check(json(score) == json(generate(plan, "123")), "deterministic composition");
        // Alternate 120 quarter BPM and 120 eighth BPM every sixteenth.
        // A pair takes 3/8 seconds, preceded by a quarter-beat pickup.
        auto accelerating = score.clone();
        var marks = array();
        for (int i = 0; i < 164; ++i)
        {
            const Q unit = i % 2 == 0 ? Q(1) : Q(1, 2);
            marks.append(object({{"at_q", Q(i, 4).write()}, {"bpm", "120"}, {"beat_unit_q", unit.write()},
                                 {"quarter_bpm", (Q(120) * unit).write()}, {"shape", "step"}}));
        }
        accelerating.getDynamicObject()->setProperty("tempo_events", marks);
        auto pickup = object({{"id", "pickup.pedal"}, {"at_q", Q(-1, 4).write()}, {"controller", 64}, {"value", 0}});
        accelerating["parts"][0].getDynamicObject()->setProperty("controllers", var(juce::Array<var>{pickup}));
        const auto timeline = preparePlayback(accelerating);
        check(timeline.origin == Q(-1, 4) && timeline.tempo.size() == 164 &&
                  timeline.events.front().seconds == 0 && timeline.durationSeconds == 30.875,
              "tempo map includes pickup and all step intervals");
        for (int i = -2; i <= 328; ++i)
        {
            const Q position(i, 8);
            const double expected = .125 + (i < 0 ? i / 16. : (i / 4) * .375 +
                std::min(i % 4, 2) / 16. + std::max(0, i % 4 - 2) / 8.);
            check(timeline.secondsAt(position) == expected && timeline.quarterAt(expected) == position.value(),
                  "pickup, tempo boundary and interior clock conversions agree");
        }
        for (const auto &event : timeline.events)
            check(timeline.quarterAt(event.seconds) == event.quarter + timeline.origin.value(),
                  "all event times round trip through the shared tempo map");
        auto musical = prompts.clone();
        musical.getDynamicObject()->setProperty("studio", object({{"swing", 50}, {"section_progressions", object({})}}));
        check(json(generate(compile(musical), "123")) == json(score), "straight swing preserves legacy scores");
        auto settings = musical["studio"];
        settings.getDynamicObject()->setProperty("swing", 65);
        settings.getDynamicObject()->setProperty("bass", "pulse");
        settings.getDynamicObject()->setProperty("section_progressions", object({{"section.1", "v ii I"}}));
        auto variedPlan = compile(musical);
        const auto varied = generate(variedPlan, "123");
        const auto &bass = items(varied["parts"][1]["notes"]);
        check(integer(bass[0], "midi_note") == 33 && integer(bass[7], "midi_note") == 28,
              "section cycle advances every bar even in the intro");
        check(Q::read(bass[1]["at_q"]) == Q(13, 20) && Q::read(bass[1]["duration_q"]) == Q(21, 80),
              "swing scales both endpoints exactly");
        check(Q::read(bass[6]["at_q"]) == Q(3) && Q::read(bass[6]["duration_q"]) == Q(3, 8) &&
                  Q::read(bass[8]["at_q"]) == Q(7, 2) + Q(13, 20),
              "partial quarter remains straight and swing resets at the mixed-meter barline");
        check(json(varied["meter_events"]) == json(score["meter_events"]) &&
                  json(varied["tempo_events"]) == json(score["tempo_events"]), "groove leaves timing maps intact");
        fails([] { studioSettings(object({{"swing", 52.5}})); }, "E_CONTRACT");
        auto invalidPlan = variedPlan.clone();
        invalidPlan["studio"].getDynamicObject()->setProperty("section_progressions", object({{"section.3", "I"}}));
        fails([&] { generate(invalidPlan, "123"); }, "E_STUDIO");
        auto separated = prompts.clone();
        separated.getDynamicObject()->setProperty("include", prompts["style"]);
        separated.getDynamicObject()->setProperty("style", "Atmospheric electronica, warm textures, hypnotic groove");
        auto separatedPlan = compile(separated);
        check(json(separatedPlan["parts"]) == json(plan["parts"]), "Include defines the exact roster");
        check(separatedPlan["key"].toString() == "D dorian", "Include defines tonality");
        check(separatedPlan["style_direction"] == separated["style"], "Style prose is retained");
        check(!bool(separatedPlan["style_applied"]), "Uninterpreted style is disclosed");
        separated.getDynamicObject()->setProperty("include", "Genre: house");
        fails([&] { compile(separated); }, "E_PROMPT");
        separated.getDynamicObject()->setProperty("include", "");
        fails([&] { compile(separated); }, "E_ROSTER");
        auto electronic = prompts.clone();
        electronic.getDynamicObject()->setProperty("style", "");
        electronic.getDynamicObject()->setProperty("include",
            "Instruments: Sub Bass, Reese Bass, Acid Bass, Synth Pluck, FM Keys, Chord Stab, "
            "Drone, Granular Texture, Clap, Open Hat, Shaker, Rim, Electronic Toms, "
            "Electronic Percussion, Analog Pad, Supersaw Lead; Key: D dorian");
        electronic.getDynamicObject()->setProperty("exclude", "");
        auto electronicPlan = compile(electronic);
        auto electronicScore = generate(electronicPlan, "123");
        check(electronicScore["parts"].size() == 16, "expanded electronic roster");
        for (const auto &part : items(electronicScore["parts"]))
            check(part["notes"].size() > 0, "each electronic role generates notes");
        check(json(electronicScore) == json(generate(electronicPlan, "123")), "electronic patterns deterministic");
        check(integer(electronicScore["parts"][0]["notes"][0], "midi_note") == 26, "sub bass register");
        check(electronicScore["parts"][2]["notes"].size() > electronicScore["parts"][0]["notes"].size(), "acid and sub have distinct rhythms");
        check(integer(electronicScore["parts"][8]["notes"][0], "midi_note") == 39, "clap MIDI mapping");
        electronic.getDynamicObject()->setProperty("exclude", "FM Keys");
        fails([&] { compile(electronic); }, "E_CONFLICT");
        electronic.getDynamicObject()->setProperty("exclude", "");
        electronic.getDynamicObject()->setProperty("include", "Instruments: Glass (pluck), Pulse (acid bass), Cloud (texture); Key: D dorian");
        check(generate(compile(electronic), "123")["parts"].size() == 3, "custom named electronic layers");
        auto keyed = prompts.clone();
        keyed.getDynamicObject()->setProperty("style", "");
        keyed.getDynamicObject()->setProperty("include", "Instruments: Pad, Lead");
        keyed.getDynamicObject()->setProperty("key", "Bb minor");
        auto keyPlan = compile(keyed);
        check(keyPlan["key"].toString() == "Bb minor" && integer(keyPlan, "root") == 10,
              "Separate key selects tonal center");
        keyed.getDynamicObject()->setProperty("include", "Instruments: Pad; Key: D dorian");
        fails([&] { compile(keyed); }, "E_CONFLICT");
        auto plain = prompts.clone();
        plain.getDynamicObject()->setProperty("style", "");
        plain.getDynamicObject()->setProperty("key", "F minor");
        plain.getDynamicObject()->setProperty("include", "piano");
        auto plainPlan = compile(plain);
        check(plainPlan["parts"].size() == 1 && plainPlan["parts"][0]["role"].toString() == "piano",
              "Bare lowercase instrument accepted");
        check(plainPlan["key"].toString() == "F minor", "Dedicated key preserved for plain Include");
        plain.getDynamicObject()->setProperty("include", "piano, Pad\nSub Bass; Glass (pluck)");
        check(compile(plain)["parts"].size() == 4, "Comma newline semicolon instrument lists accepted");
        plain.getDynamicObject()->setProperty("include", "piano, Piano");
        fails([&] { compile(plain); }, "E_ROSTER");
        plain.getDynamicObject()->setProperty("include", "unrecognized instrument");
        fails([&] { compile(plain); }, "E_INSTRUMENT");
        auto bad = prompts.clone();
        bad.getDynamicObject()->setProperty("exclude", "Bass");
        fails([&] { compile(bad); }, "E_CONFLICT");
        bad = prompts.clone();
        bad.getDynamicObject()->setProperty("structure", "please make a song");
        fails([&] { compile(bad); }, "E_PROMPT");
        bad = prompts.clone();
        bad.getDynamicObject()->setProperty(
            "structure", "[Tempo: 120 BPM; beat=quarter][Tempo: 130 BPM; beat=quarter][Section: A; bars=4]");
        fails([&] { compile(bad); }, "E_CONFLICT");
        bad = prompts.clone();
        bad.getDynamicObject()->setProperty("structure", "[Section: A; bars=4294967300]");
        fails([&] { compile(bad); }, "E_LIMIT");
        bad = prompts.clone();
        bad.getDynamicObject()->setProperty("structure",
                                            "[Tempo: 120 BPM; beat=quarter][Section: A; bars=1][Tempo: 90 "
                                            "BPM; beat=quarter][Meter: 3/4; groups=3][Section: B; bars=1]");
        auto scoped = compile(bad);
        check(Q::read(scoped["duration_q"]) == Q(7), "section meter override does not leak");
        check(scoped["tempo_events"][1]["bpm"].toString() == "120",
              "section tempo returns to global default");
        fails([] { parseJson(String::repeatedString("[", 65) + "0" + String::repeatedString("]", 65)); },
              "E_LIMIT");
        auto invalid = score.clone();
        invalid["parts"][0]["notes"].getArray()->add(invalid["parts"][0]["notes"][0].clone());
        fails([&] { validateScore(invalid); }, "E_ID");
        Session session;
        session.propose(prompts);
        auto hash = session.candidateDigest;
        fails([&] { session.accept(0, "bad", "accept.1"); }, "E_DIGEST");
        session.accept(0, hash, "accept.1");
        check(session.revision == 1, "accept increments");
        session.accept(0, hash, "accept.1");
        check(session.revision == 1, "accept idempotent");
        auto original = json(session.accepted);
        session.lockPart("part.bass", true);
        auto request = object({{"base_revision", 1},
                               {"part_ids", var(juce::Array<var>{"part.bass"})},
                               {"start_q", Q().write()},
                               {"end_q", Q(41).write()},
                               {"operation", "transpose"},
                               {"amount", 12}});
        Session studioSession;
        studioSession.propose(musical);
        const auto dryDigest = studioSession.candidateDigest;
        const auto dryNotes = json(studioSession.candidate);
        auto wet = musical.clone();
        wet["studio"].getDynamicObject()->setProperty("effects", "space");
        studioSession.propose(wet);
        check(json(studioSession.candidate) == dryNotes && studioSession.candidateDigest != dryDigest,
              "approval distinguishes different effects with identical MIDI");
        fails([&] { studioSession.accept(0, dryDigest, "old.sound"); }, "E_DIGEST");
        studioSession.accept(0, studioSession.candidateDigest, "new.sound");
        auto preview = studioSession.propose(prompts);
        check(integer(preview["accepted_plan"]["studio"], "swing") == 65 &&
                  integer(preview["plan"]["studio"], "swing") == 50,
              "snapshot exposes the accepted and candidate interpretations separately");
        fails([&] { studioSession.proposeRevision(request); }, "E_STATE");
        check(json(studioSession.candidate) == json(preview["candidate"]),
              "blocked revision leaves pending candidate intact");
        studioSession.reject();
        studioSession.proposeRevision(request);
        check(text(studioSession.plan["studio"], "effects") == "space", "revision keeps accepted sound");
        const auto revisionDigest = studioSession.candidateDigest;
        studioSession.plan["studio"].getDynamicObject()->setProperty("effects", "grit");
        fails([&] { studioSession.accept(1, revisionDigest, "changed.plan"); }, "E_DIGEST");
        studioSession.reject();
        Session recalled;
        recalled.restore(parseJson(json(studioSession.project())));
        check(json(recalled.accepted) == json(studioSession.accepted) &&
                  text(recalled.plan["studio"]["section_progressions"], "section.1") == "v ii I" &&
                  integer(recalled.plan["studio"], "swing") == 65,
              "section cycles and swing persist without regeneration");
        fails([&] { session.proposeRevision(request); }, "E_LOCK");
        check(json(session.accepted) == original, "rejected edit preserves accepted data");
        request.getDynamicObject()->setProperty("part_ids", var(juce::Array<var>{"part.lead"}));
        session.proposeRevision(request);
        check(json(session.candidate["parts"][1]) == json(session.accepted["parts"][1]),
              "unaffected part preserved");
        session.reject();
        fails([&] { session.accept(1, hash, "late.1"); }, "E_STALE");
        session.proposeRevision(request);
        session.accept(1, session.candidateDigest, "accept.2");
        auto changed = session.accepted.clone();
        session.undo();
        check(json(session.accepted["parts"]) == json(parseJson(original)["parts"]), "undo events");
        session.redo();
        check(json(session.accepted["parts"]) == json(changed["parts"]), "redo events");
        check(session.revision == 4, "monotonic revisions");
        auto temp = juce::File::getSpecialLocation(juce::File::tempDirectory)
                        .getChildFile("signature-test-" + juce::Uuid().toString());
        temp.createDirectory();
        try
        {
            auto file = temp.getChildFile("test.signature");
            saveProject(session.project(), file);
            Session loaded;
            loaded.restore(loadProject(file));
            check(json(loaded.accepted) == json(session.accepted), "offline replay equality");
            check(json(loaded.locks) == json(session.locks), "locks persisted");
            var selected = var(juce::Array<var>{"part.bass", "part.pad"});
            fails([&] { exportParts(session.accepted, temp.getChildFile("strict"), selected); },
                  "E_TEMPO_APPROVAL");
            check(!temp.getChildFile("strict").exists(), "failed export not published");
            auto manifest = exportParts(session.accepted, temp.getChildFile("export"), selected, true);
            check(manifest["files"].size() == 2, "one file per selected part");
            check(double(manifest["elapsed_error_bound_seconds"]) > 0, "tempo rounding disclosed");
            fails([&] { exportParts(session.accepted, temp.getChildFile("export"), selected, true); },
                  "E_EXISTS");
            auto envelope = parseJson(file.loadFileAsString());
            envelope["project"]["score"].getDynamicObject()->setProperty("seed", "tampered");
            file.replaceWithText(json(envelope));
            fails([&] { loadProject(file); }, "E_CHECKSUM");
            auto playback = preparePlayback(score);
            check(!playback.events.empty() && playback.durationSeconds > 0, "prepared native playback");
            for (size_t i = 1; i < playback.events.size(); ++i)
                check(playback.events[i - 1].seconds <= playback.events[i].seconds, "ordered playback");
            auto importable = score.clone();
            importable.getDynamicObject()->setProperty(
                "tempo_events", var(juce::Array<var>{object({{"at_q", Q().write()},
                                                             {"bpm", "120"},
                                                             {"beat_unit_q", Q(1).write()},
                                                             {"quarter_bpm", Q(120).write()},
                                                             {"shape", "step"}})}));
            auto bundle = exportParts(importable, temp.getChildFile("import-source"),
                                      var(juce::Array<var>{"part.bass"}));
            auto sourceFile =
                temp.getChildFile("import-source").getChildFile(bundle["files"][0]["file"].toString());
            Session imported;
            imported.proposeImport(sourceFile);
            imported.accept(0, imported.candidateDigest, "import.accept");
            check(imported.locks[0].toString() == "part.import", "imported part locked");
            auto &oldNotes = items(importable["parts"][1]["notes"]);
            auto &newNotes = items(imported.accepted["parts"][0]["notes"]);
            check(oldNotes.size() == newNotes.size(), "import note count");
            for (int i = 0; i < oldNotes.size(); ++i)
            {
                check(oldNotes[i]["at_q"] == newNotes[i]["at_q"] ||
                          json(oldNotes[i]["at_q"]) == json(newNotes[i]["at_q"]),
                      "import exact onset");
                check(integer(oldNotes[i], "midi_note") == integer(newNotes[i], "midi_note"), "import pitch");
            }
            check(imported.project()["source"]["bytes_base64"].toString().isNotEmpty(),
                  "source bytes retained");
            auto previousPrompts = json(session.project()["prompts"]);
            session.lockPart("part.bass", false);
            auto alternative = prompts.clone();
            alternative.getDynamicObject()->setProperty("seed", "999");
            session.propose(alternative);
            check(json(session.project()["prompts"]) == previousPrompts,
                  "unaccepted prompts cannot overwrite saved project");
            session.reject();
            check(json(session.prompts) == previousPrompts, "discard restores accepted interpretation");
        }
        catch (...)
        {
            temp.deleteRecursively();
            throw;
        }
        temp.deleteRecursively();
        std::cout << checks << " kernel checks passed\n";
        return 0;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
