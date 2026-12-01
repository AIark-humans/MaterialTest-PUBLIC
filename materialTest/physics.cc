#include "physics.hh"
#include "G4EmStandardPhysics.hh"
#include "G4HadronElasticPhysics.hh"
#include "G4HadronPhysicsFTFP_BERT_HP.hh"

PhysicsList::PhysicsList() {
	RegisterPhysics(new G4EmStandardPhysics());
	RegisterPhysics(new G4HadronElasticPhysics());
	RegisterPhysics(new G4HadronPhysicsFTFP_BERT_HP());
}

PhysicsList::~PhysicsList(){}
