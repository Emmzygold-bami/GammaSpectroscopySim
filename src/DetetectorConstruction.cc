#include "DetectorConstruction.hh"

#include "G4NistManager.hh"
#include "G4Material.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4Tubs.hh"
#include "G4Color.hh"
#include "G4VisAttributes.hh"

DetectorConstruction::DetectorConstruction()
{}

DetectorConstruction::~DetectorConstruction()
{}

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    auto* nist = G4NistManager::Instance();

    auto* air = nist->FindOrBuildMaterial("G4_AIR");
    auto* Nal = nist->FindOrBuildMaterial("G4_SODIUM_IODIDE");
    auto* Al = nist->FindOrBuildMaterial("G4_Al");
    auto* Pb = nist->FindOrBuildMaterial("G4_Pb");

    G4double worldSize = 1.0*m;

    auto* solidWorld =
        new G4Box("World",
                  worldSize/2,
                  worldSize/2,
                  worldSize/2);

    auto* logicWorld =
        new G4LogicalVolume(solidWorld,
                            air,
                            "World");
    
    auto* physWorld =
        new G4PVPlacement(
        nullptr,
        G4ThreeVector(),
        logicWorld,
        "World",
        nullptr,
        false,
        0,
        true);

    // ===================== Nal(Tl) Detector =====================

    // Dimemension (3" x 3")
    G4double detectorRadius = 3.81*cm;
    G4double detectorLength = 7.62*cm;

    // Solid
    auto* detectorSolid =
        new G4Tubs("Detector",
                   0.,
                   detectorRadius,
                   detectorLength/2.,
                   0.*deg,
                   360.*deg);

    // Logical volume
    auto* detectorLogic =
        new G4LogicalVolume(detectorSolid,
                            Nal,
                            "Detector");

    // Placement
    new G4PVPlacement(
        nullptr,
        G4ThreeVector(0.,0.,20.*cm),
        detectorLogic,
        "Detector",
        logicWorld,
        false,
        0,
        true);

    // Aluminium Housing

    G4double housingThickness = 2.0*mm;

    auto* housingSolid =
        new G4Tubs("Housing",
                   detectorRadius,
                   detectorRadius + housingThickness,
                   detectorLength/2. + housingThickness,
                   0.*deg,
                   360.*deg);

    auto* housingLogic =
        new G4LogicalVolume(housingSolid,
                            Al,
                            "Housing");

    new G4PVPlacement(
        nullptr,
        G4ThreeVector(0.,0.,20.*cm),
        housingLogic,
        "Housing",
        logicWorld,
        false,
        0,
        true);
    
    // Lead Shield

    G4double shieldThickness = 5.0*cm;

    auto* shieldSolid =
        new G4Tubs("LeadShield",
                   detectorRadius + housingThickness,
                   detectorRadius + housingThickness + shieldThickness,
                   detectorLength/2. + housingThickness,
                   0.*deg,
                   360.*deg);
    
    auto* shieldLogic =
        new G4LogicalVolume(shieldSolid,
                            Pb,
                            "LeadShield");

    new G4PVPlacement(
        nullptr,
        G4ThreeVector(0.,0.,20.*cm),
        shieldLogic,
        "LeadShield",
        logicWorld,
        false,
        0,
        true);
    
    // Visualization
    auto* detectorVis = new G4VisAttributes(G4Color::Blue());
    detectorLogic->SetVisAttributes(detectorVis);

    auto* housingVis = new G4VisAttributes(G4Color::Gray());
    housingLogic->SetVisAttributes(housingVis);

    auto* shieldVis = new G4VisAttributes(G4Color::Red());
    shieldLogic->SetVisAttributes(shieldVis);

    return physWorld;
}