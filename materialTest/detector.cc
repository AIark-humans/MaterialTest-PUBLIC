#include "detector.hh"

#include "G4LogicalVolume.hh"
#include "G4Step.hh"
#include "G4SystemOfUnits.hh"
#include "G4VPhysicalVolume.hh"

SensitiveDetector::SensitiveDetector(const G4String& name) : G4VSensitiveDetector(name)
{
}

void SensitiveDetector::Reset()
{
    totalDose = 0.0;
    highRiskEvents = 0;
}

G4bool SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    const G4double depositedEnergy = step->GetTotalEnergyDeposit();
    if (depositedEnergy <= 0.0) {
        return true;
    }

    constexpr G4double letThreshold = 10.0 * keV / um;
    const G4double stepLength = step->GetStepLength();
    if (stepLength > 0.0 && depositedEnergy / stepLength > letThreshold) {
        ++highRiskEvents;
    }

    const auto* physicalVolume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume();
    const G4double detectorMass = physicalVolume->GetLogicalVolume()->GetMass();
    totalDose += depositedEnergy / detectorMass;
    return true;
}
