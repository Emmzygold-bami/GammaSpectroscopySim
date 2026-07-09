#include "RunAction.hh"

#include "G4Run.hh"
#include "G4RunManager.hh"
#include "AnalysisManager.hh"

RunAction::RunAction()
: G4UserRunAction()
{
}

RunAction::~RunAction()
{
    if (outFile.is_open())
        outFile.close();
}

void RunAction::BeginOfRunAction(const G4Run*)
{
    outFile.open("energy_deposition.csv");
    outFile << "Energy_keV" << std::endl;
    G4RunManager::GetRunManager()->SetRandomNumberStore(false);
}

void RunAction::EndOfRunAction(const G4Run*)
{
    AnalysisManager::Instance()->SaveSpectrum("spectrum.csv");
    
    if (outFile.is_open())
        outFile.close();
}

void RunAction::SaveEnergy(double energy)
{
    if (outFile.is_open())
        outFile << energy << std::endl;
}