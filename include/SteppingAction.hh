#ifndef B4aSteppingAction_h
#define B4aSteppingAction_h 1

#include "G4UserSteppingAction.hh"
#include "globals.hh"  // <- necesario para G4int

namespace B4
{
    class DetectorConstruction;
}

namespace B4a
{

    class EventAction;

    class SteppingAction : public G4UserSteppingAction
    {
    public:
        SteppingAction(const B4::DetectorConstruction* detConstruction,
            EventAction* eventAction);
        ~SteppingAction() override = default;

        void UserSteppingAction(const G4Step* step) override;

        // Getter para el número de fotones contados
        G4int GetPhotonCount() const { return fPhotonCount; }

    private:
        const B4::DetectorConstruction* fDetConstruction = nullptr;
        EventAction* fEventAction = nullptr;

        G4int fPhotonCount = 0; // <- asegúrate de usar G4int, no int
    };

}

#endif
