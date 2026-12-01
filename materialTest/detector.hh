#ifndef DETECTOR_HH
#define DETECTOR_HH

#include <cstdint>

#include "G4VSensitiveDetector.hh"

class SensitiveDetector : public G4VSensitiveDetector
{
public:
    explicit SensitiveDetector(const G4String& name);
    ~SensitiveDetector() override = default;

    G4double GetTotalDose() const { return totalDose; }
    std::uint64_t GetHighRiskEvents() const { return highRiskEvents; }
    void Reset();

private:
    G4bool ProcessHits(G4Step* step, G4TouchableHistory*) override;

    G4double totalDose = 0.0;
    std::uint64_t highRiskEvents = 0;
};

#endif
