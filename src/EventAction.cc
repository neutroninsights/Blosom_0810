#include "EventAction.hh"
#include "RunAction.hh"

#include "G4AnalysisManager.hh"
#include "G4RunManager.hh"
#include "G4Event.hh"
#include "G4UnitsTable.hh"

#include "Randomize.hh"
#include <iomanip>

namespace B4a
{

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    void EventAction::BeginOfEventAction(const G4Event* /*event*/)
    {
        // initialisation per event
        fEnergySiPM = 0.;
        fEnergySiPM2 = 0.;

    }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    void EventAction::EndOfEventAction(const G4Event* event)
    {


        G4int nPrimaries = event->GetNumberOfPrimaryVertex();

        for (G4int iVertex = 0; iVertex < nPrimaries; ++iVertex) {
            G4PrimaryVertex* vertex = event->GetPrimaryVertex(iVertex);

            G4PrimaryParticle* primary = vertex->GetPrimary();

            //G4cout << "PDG code: " << primary->GetPDGcode() << G4endl;

            if (primary->GetPDGcode() == 2112) { // neutron=2112; gamma=22
                // get analysis manager
                auto analysisManager = G4AnalysisManager::Instance();

                // fill histograms
               // analysisManager->FillH1(0, fEnergyDet);


                // fill ntuple
                //analysisManager->FillNtupleDColumn(0, fEnergyDet);
               // analysisManager->AddNtupleRow();

                // Print per event (modulo n)
                //
                auto eventID = event->GetEventID();
                auto printModulo = G4RunManager::GetRunManager()->GetPrintProgress();


            }
        }
    }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo.....

}