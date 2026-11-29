#ifndef MATERIAL_TEST_PCB_CONSTRUCTION_HH
#define MATERIAL_TEST_PCB_CONSTRUCTION_HH

#include "G4String.hh"
#include "G4Types.hh"
#include "G4VUserDetectorConstruction.hh"

#include <vector>

class G4LogicalVolume;
class G4Material;
class UpsetDetector;
struct SimulationConfig;

class DetectorConstruction : public G4VUserDetectorConstruction {
public:
    explicit DetectorConstruction(SimulationConfig& config);

    G4VPhysicalVolume* Construct() override;
    void ConstructSDandField() override;

    void SetShieldThickness(G4double thickness);
    UpsetDetector& GetUpsetDetector() const;
    static G4Material* BuildShieldMaterial(const G4String& material);

private:
    SimulationConfig& fConfig;
    std::vector<G4LogicalVolume*> fSensitiveCells;
    UpsetDetector* fUpsetDetector = nullptr;
};

#endif
