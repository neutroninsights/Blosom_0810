#ifndef B4aEventAction_h
#define B4aEventAction_h 1

#include "G4UserEventAction.hh"
#include "globals.hh"

namespace B4a
{

    /// Event action class
    ///
    /// It defines data members to hold the energy deposit and track lengths
    /// of charged particles in Absober and Gap layers:
    /// - fEnergyAbs, fEnergyGap, fTrackLAbs, fTrackLGap
    /// which are collected step by step via the functions
    /// - AddAbs(), AddGap()

    class EventAction : public G4UserEventAction
    {
    public:
        EventAction() = default;
        ~EventAction() override = default;

        void  BeginOfEventAction(const G4Event* event) override;
        void    EndOfEventAction(const G4Event* event) override;


        void AddSiPM(G4double de);
        void AddSiPM2(G4double de);

    private:
        G4double  fEnergySiPM = 0.;
        G4double  fEnergySiPM2 = 0.;
    };

    // inline functions

    inline void EventAction::AddSiPM(G4double de) {
        fEnergySiPM += de;
    }

    inline void EventAction::AddSiPM2(G4double de) {
        fEnergySiPM2 += de;
    }
    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
}
#endif