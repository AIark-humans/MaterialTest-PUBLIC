#ifndef MATERIAL_TEST_SIMULATION_CONFIG_HH
#define MATERIAL_TEST_SIMULATION_CONFIG_HH

#include "G4String.hh"
#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"
#include "G4Types.hh"

inline constexpr G4double kWorldHalfLength = 0.5 * m;

struct ShieldConfig {
    G4String material = "G4_Al";
    G4double thickness = 3 * mm;
    G4double width = 90 * mm;
    G4double height = 65 * mm;
    G4double distanceToDetector = 2 * mm;
};

struct BeamConfig {
    G4double energy = 40 * MeV;
    G4ThreeVector position;
    G4double radius = 0;
    bool sampleShieldFace = true;
};

struct ElectronicsConfig {
    G4String beamTarget = "board";
    G4double criticalChargeFc = 0.20;
    G4double collectionWindow = 100 * picosecond;
    G4int replayEvent = -1;
    G4String replayScenario;

    G4int HistoryId(G4int eventId) const { return replayEvent >= 0 ? replayEvent : eventId; }
};

struct RunConfig {
    G4int numberOfEvents = 100000;
    G4String outputCsvFilename = "electronics_upsets.csv";
    long randomSeed = 12345;
    bool interactive = false;
    G4String visualizationMacro;
};

struct SimulationConfig {
    ShieldConfig shield;
    BeamConfig beam;
    ElectronicsConfig electronics;
    RunConfig run;
};

#endif
