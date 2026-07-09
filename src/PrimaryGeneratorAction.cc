#include "PrimaryGeneratorAction.hh"

#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4Gamma.hh"
#include "G4Event.hh"
#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"

PrimaryGeneratorAction::PrimaryGeneratorAction()
{
    fParticleGun = new G4ParticleGun(1);

    auto particle = G4Gamma::GammaDefinition();
    fParticleGun->SetParticleDefinition(particle);

    // 662 keV gamma (Cs-137)
    fParticleGun->SetParticleEnergy(662*keV);

    // Source position
    fParticleGun->SetParticlePosition(G4ThreeVector(0.,0.,-20.*cm));

    // Fire toward detector
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0.,0.,1.));
}
PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
    delete fParticleGun;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
    fParticleGun->GeneratePrimaryVertex(anEvent);
}