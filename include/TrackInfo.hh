#ifndef TrackInfo_h
#define TrackInfo_h 1

#include "G4VUserTrackInformation.hh"
#include "globals.hh"

class TrackInfo : public G4VUserTrackInformation {
public:
    TrackInfo()
        : neutronCounted(false),
        countedInScintillator(false),
        neutronDepositedEnergy(false),
        touchedGround(false) // nuevo flag
    {
    }

    ~TrackInfo() override = default;

    // Evitar copias accidentales
    TrackInfo(const TrackInfo&) = delete;
    TrackInfo& operator=(const TrackInfo&) = delete;

    // === Variables existentes ===
    G4bool neutronCounted;
    G4bool countedInScintillator;
    G4bool neutronDepositedEnergy;

    // === NUEVA VARIABLE ===
    G4bool touchedGround;
};

#endif
