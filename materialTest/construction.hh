#ifndef CONSTRUCTION_HH
#define CONSTRUCTION_HH

#include <memory>

#include "G4VUserDetectorConstruction.hh"

class G4GenericMessenger;
class G4LogicalVolume;
class G4Material;
class SensitiveDetector;

enum class ShieldMaterial { Aluminum, HDPE, Carbon };

class DetectorConstruction : public G4VUserDetectorConstruction
{
public:
    DetectorConstruction();
    ~DetectorConstruction() override;

    G4VPhysicalVolume* Construct() override;
    SensitiveDetector* GetSensitiveDetector() const;

    void SetShieldThickness(G4double thickness) { shieldDepth = thickness; }
    G4double GetShieldThickness() const { return shieldDepth; }
    void SetShieldMaterial(ShieldMaterial material);

private:
    void ConstructSDandField() override;

    G4Material* worldMaterial;
    G4Material* detectorMaterial;
    G4Material* aluminum;
    G4Material* hdpe;
    G4Material* carbon;
    G4Material* shieldMaterial;
    G4LogicalVolume* logicDetector = nullptr;
    G4double shieldDepth;
    std::unique_ptr<G4GenericMessenger> messenger;
};

#endif
