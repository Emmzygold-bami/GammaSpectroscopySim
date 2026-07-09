#include "SteppingAction.hh"

#include "G4Step.hh"

SteppingAction::SteppingAction()
: G4UserSteppingAction()
{
}

SteppingAction::~SteppingAction()
{
}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    // We will process every particle step here later.
    // This is where we'll record energy deposition,
    // detector hits, and particle tracking.
}