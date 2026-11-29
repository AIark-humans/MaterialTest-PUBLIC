#include "StudyOptions.hh"

#include "ElectronicsStudy.hh"
#include "SimulationConfig.hh"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {
    G4double ReadFiniteNumber(const std::string& option, const std::string& value)
    {
        std::size_t parsed = 0;
        try {
            const auto number = std::stod(value, &parsed);
            if (parsed == value.size() && std::isfinite(number)) {
                return number;
            }
        } catch (const std::logic_error&) {
            // Report the option for malformed and out-of-range inputs.
        }
        throw std::invalid_argument(option + " requires a finite number.");
    }

    long ReadInteger(const std::string& option, const std::string& value)
    {
        std::size_t parsed = 0;
        try {
            const auto number = std::stol(value, &parsed);
            if (parsed == value.size()) {
                return number;
            }
        } catch (const std::logic_error&) {
            // Report the option for malformed and out-of-range inputs.
        }
        throw std::invalid_argument(option + " requires an integer.");
    }

    G4int ReadEventNumber(const std::string& option, const std::string& value, G4int minimum)
    {
        const auto number = ReadInteger(option, value);
        if (number < minimum || number > std::numeric_limits<G4int>::max()) {
            throw std::invalid_argument(option + " is outside the supported event range.");
        }
        return static_cast<G4int>(number);
    }

    void PrintHelp()
    {
        std::cout
            << "Usage: matTest [--events N] [--energy MEV] [--seed N] [--output FILE]\n"
            << "Shield: [--shield-material MATERIAL] [--shield-thickness-mm MM] [--shield-gap-mm MM]\n"
            << "Beam: [--beam-target board|mcu|memory] [--beam-radius-mm MM]\n"
            << "Scoring: [--critical-charge-fc FC] [--collection-window-ps PS]\n"
            << "Replay: [--replay-event ID] [--replay-scenario unshielded|shielded]\n"
            << "Visualization: [--vis] [--vis-macro FILE]\n"
            << "The default beam uniformly samples the shield's full 90 x 65 mm face.\n";
    }
}

void ApplyCommandLineArguments(SimulationConfig& config, int argc, char* argv[])
{
    bool radiusSpecified = false;
    for (int index = 1; index < argc; ++index) {
        const std::string option = argv[index];
        if (option == "--help") {
            PrintHelp();
            std::exit(EXIT_SUCCESS);
        }
        if (option == "--vis") {
            config.run.interactive = true;
            continue;
        }
        if (index + 1 == argc || argv[index + 1][0] == '\0') {
            throw std::invalid_argument("Missing value for " + option);
        }
        const std::string value = argv[++index];
        if (option == "--events") {
            config.run.numberOfEvents = ReadEventNumber(option, value, 1);
        } else if (option == "--output") {
            config.run.outputCsvFilename = value;
        } else if (option == "--seed") {
            config.run.randomSeed = ReadInteger(option, value);
        } else if (option == "--energy") {
            config.beam.energy = ReadFiniteNumber(option, value) * MeV;
        } else if (option == "--shield-material") {
            config.shield.material = value;
        } else if (option == "--shield-thickness-mm") {
            config.shield.thickness = ReadFiniteNumber(option, value) * mm;
        } else if (option == "--shield-gap-mm") {
            config.shield.distanceToDetector = ReadFiniteNumber(option, value) * mm;
        } else if (option == "--beam-radius-mm") {
            config.beam.radius = ReadFiniteNumber(option, value) * mm;
            radiusSpecified = true;
        } else if (option == "--beam-target") {
            config.electronics.beamTarget = value;
        } else if (option == "--critical-charge-fc") {
            config.electronics.criticalChargeFc = ReadFiniteNumber(option, value);
        } else if (option == "--collection-window-ps") {
            config.electronics.collectionWindow = ReadFiniteNumber(option, value) * picosecond;
        } else if (option == "--replay-event") {
            config.electronics.replayEvent = ReadEventNumber(option, value, 0);
        } else if (option == "--replay-scenario") {
            config.electronics.replayScenario = value;
        } else if (option == "--vis-macro") {
            config.run.visualizationMacro = value;
        } else {
            throw std::invalid_argument("Unknown command-line option: " + option);
        }
    }
    const bool targetBoard = config.electronics.beamTarget == "board";
    config.beam.sampleShieldFace = targetBoard && !radiusSpecified;
    if (!targetBoard && !radiusSpecified) {
        config.beam.radius = 0.5 * mm;
    }
    ConfigureElectronics(config);
}
