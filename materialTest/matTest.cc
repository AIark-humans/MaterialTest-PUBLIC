#include <charconv>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"

#include "construction.hh"
#include "detector.hh"
#include "generator.hh"
#include "physics.hh"

namespace {
constexpr G4int defaultEvents = 100000000;
constexpr G4int energiesMeV[] = {10, 25, 50, 100, 300};

struct ShieldCase {
    ShieldMaterial material;
    const char* name;
};

constexpr ShieldCase shields[] = {
    { ShieldMaterial::Aluminum, "Aluminum" },
    { ShieldMaterial::HDPE, "HDPE" },
    { ShieldMaterial::Carbon, "Carbon" },
};
}

int main(int argc, char** argv)
{
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        std::cout << "Usage: matTest [--events N]\n"
                  << "N is the number of protons per configuration (default " << defaultEvents << ").\n";
        return 0;
    }

    G4int events = defaultEvents;
    if (argc != 1) {
        if (argc != 3 || std::string_view(argv[1]) != "--events") {
            std::cerr << "Usage: matTest [--events N]\n";
            return 1;
        }
        const std::string_view count(argv[2]);
        const auto result = std::from_chars(count.data(), count.data() + count.size(), events);
        if (result.ec != std::errc{} || result.ptr != count.data() + count.size() || events <= 0) {
            std::cerr << "--events requires a positive integer in the Geant4 event-count range.\n";
            return 1;
        }
    }

    G4RunManager runManager;
    auto* construction = new DetectorConstruction();
    runManager.SetUserInitialization(construction);
    runManager.SetUserInitialization(new PhysicsList());
    auto* generator = new PrimaryGenerator();
    runManager.SetUserAction(generator);
    runManager.Initialize();

    auto* detector = construction->GetSensitiveDetector();
    if (detector == nullptr) {
        std::cerr << "The silicon sensitive detector did not initialize.\n";
        return 1;
    }

    for (const auto energy : energiesMeV) {
        generator->SetParticleEnergy(energy * MeV);
        const auto filename = "helios_proton_" + std::to_string(energy) + "MeV.csv";
        std::ofstream output(filename);
        if (!output) {
            std::cerr << "Cannot open " << filename << " for writing.\n";
            return 1;
        }
        output << "Material, Thickness (cm), Dose (rad), High Risk Events\n";

        for (const auto& shield : shields) {
            construction->SetShieldMaterial(shield.material);
            for (G4int depthMm = 20; depthMm <= 150; depthMm += 5) {
                construction->SetShieldThickness(depthMm * mm);
                runManager.ReinitializeGeometry(true);
                detector->Reset();
                runManager.BeamOn(events);

                const G4double thicknessCm = construction->GetShieldThickness() / cm;
                const G4double doseRad = detector->GetTotalDose() / gray * 100.0;
                const auto highRiskEvents = detector->GetHighRiskEvents();
                G4cout << energy << " MeV, " << shield.name << ", " << thicknessCm << " cm, "
                       << doseRad << " rad, " << highRiskEvents << " high-risk steps" << G4endl;
                output << shield.name << ',' << thicknessCm << ',' << doseRad << ','
                       << highRiskEvents << '\n';
            }
        }

        output.close();
        if (!output) {
            std::cerr << "Cannot finish writing " << filename << ".\n";
            return 1;
        }
    }

    return 0;
}
