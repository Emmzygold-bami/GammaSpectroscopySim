#include "EventAction.hh"
#include "RunAction.hh"

#include "G4Event.hh"
#include "G4RunManager.hh"
#include "AnalysisManager.hh"

EventAction::EventAction()
: G4UserEventAction(),
  fEnergy(0.)
{
}

EventAction::~EventAction()
{
}

void EventAction::BeginOfEventAction(const G4Event*)
{
    fEnergy = 0.;
}

void EventAction::EndOfEventAction(const G4Event*)
{
    const RunAction* runAction =
        static_cast<const RunAction*>(
            G4RunManager::GetRunManager()->GetUserRunAction());

const_cast<RunAction*>(runAction)->SaveEnergy(fEnergy);
AnalysisManager::Instance()->FillSpectrum(fEnergy);
}

void EventAction::AddEnergy(double energy)
{
    fEnergy += energy;
}