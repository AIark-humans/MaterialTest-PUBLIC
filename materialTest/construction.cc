#include "construction.hh"

#include "G4Box.hh"
#include "G4GenericMessenger.hh"
#include "G4LogicalVolume.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4PVPlacement.hh"
#include "G4SDManager.hh"
#include "G4SystemOfUnits.hh"

#include "detector.hh"

namespace {
constexpr char siliconDetectorName[] = "/helios/materialTest/silicon";
}

DetectorConstruction::DetectorConstruction() : shieldDepth(5.0 * cm)
{
    auto* nist = G4NistManager::Instance();
    worldMaterial = nist->FindOrBuildMaterial("G4_Galactic");
    detectorMaterial = nist->FindOrBuildMaterial("G4_Si");
    aluminum = nist->FindOrBuildMaterial("G4_Al");

    // Public release replacement shield. This block is 100% elemental carbon.
    carbon = nist->FindOrBuildMaterial("G4_C");

    hdpe = G4Material::GetMaterial("HELIOS_HDPE", false);
    if (hdpe == nullptr) {
        hdpe = new G4Material("HELIOS_HDPE", 0.961 * g / cm3, 2);
        hdpe->AddElement(nist->FindOrBuildElement("C"), 1);
        hdpe->AddElement(nist->FindOrBuildElement("H"), 2);
    }

    shieldMaterial = aluminum;
    messenger = std::make_unique<G4GenericMessenger>(this, "/shield/", "Shield construction");
    messenger->DeclarePropertyWithUnit("depth", "cm", shieldDepth, "Thickness of shield");
}

DetectorConstruction::~DetectorConstruction() = default;

void DetectorConstruction::SetShieldMaterial(ShieldMaterial material)
{
    switch (material) {
    case ShieldMaterial::Aluminum:
        shieldMaterial = aluminum;
        break;
    case ShieldMaterial::HDPE:
        shieldMaterial = hdpe;
        break;
    case ShieldMaterial::Carbon:
        shieldMaterial = carbon;
        break;
    }
}

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    auto* solidWorld = new G4Box("solidWorld", 0.5 * m, 0.5 * m, 0.5 * m);
    auto* logicWorld = new G4LogicalVolume(solidWorld, worldMaterial, "logicWorld");
    auto* physWorld = new G4PVPlacement(nullptr, G4ThreeVector(), logicWorld, "physWorld",
                                        nullptr, false, 0, true);

    constexpr G4double detectorZ = 40.0 * cm;
    constexpr G4double detectorHalfDepth = 2.5 * cm;
    auto* solidDetector = new G4Box("solidDetector", 30.0 * cm, 30.0 * cm, detectorHalfDepth);
    logicDetector = new G4LogicalVolume(solidDetector, detectorMaterial, "LogicDetector");
    new G4PVPlacement(nullptr, G4ThreeVector(0., 0., detectorZ), logicDetector, "physDetector",
                      logicWorld, false, 0, true);

    constexpr G4double shieldGap = 5.0 * cm;
    const G4double shieldHalfDepth = shieldDepth / 2.0;
    const G4double shieldZ = detectorZ - detectorHalfDepth - shieldGap - shieldHalfDepth;
    auto* solidShield = new G4Box("solidShield", 20.0 * cm, 20.0 * cm, shieldHalfDepth);
    auto* logicShield = new G4LogicalVolume(solidShield, shieldMaterial, "LogicShield");
    new G4PVPlacement(nullptr, G4ThreeVector(0., 0., shieldZ), logicShield, "physShield",
                      logicWorld, false, 0, true);

    return physWorld;
}

SensitiveDetector* DetectorConstruction::GetSensitiveDetector() const
{
    auto* manager = G4SDManager::GetSDMpointerIfExist();
    if (manager == nullptr) {
        return nullptr;
    }
    return static_cast<SensitiveDetector*>(manager->FindSensitiveDetector(siliconDetectorName, false));
}

void DetectorConstruction::ConstructSDandField()
{
    auto* detector = GetSensitiveDetector();
    if (detector == nullptr) {
        detector = new SensitiveDetector(siliconDetectorName);
        G4SDManager::GetSDMpointer()->AddNewDetector(detector);
    }
    SetSensitiveDetector(logicDetector, detector);
}
