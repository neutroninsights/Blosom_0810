#ifndef B4DetectorConstruction_h
#define B4DetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"
#include "globals.hh"
#include "G4OpticalSurface.hh"
#include "G4ThreeVector.hh"
class G4VPhysicalVolume;
class G4GlobalMagFieldMessenger;

namespace B4
{
    struct FiberInfo {
        int layer;
        int index;
        G4ThreeVector position;
        int photonCount = 0;
    };


    class DetectorConstruction : public G4VUserDetectorConstruction
    {
    public:
        DetectorConstruction() = default;
        ~DetectorConstruction() override = default;

    public:
        G4VPhysicalVolume* Construct() override;
        void ConstructSDandField() override;

        // get methods
        //
        const G4VPhysicalVolume* GetSiPMPV() const;
        const G4VPhysicalVolume* GetSiPM2PV() const;
        G4OpticalSurface* sipmSurface;
        void AddPhotonToFiber(int copyNo) {
            if (copyNo >= 0 && copyNo < fibers.size())
                fibers[copyNo].photonCount++;
        }

        const std::vector<FiberInfo>& GetFibers() const { return fibers; }


    private:
        std::vector<FiberInfo> fibers;
        // methods
        //
        void DefineMaterials();
        G4VPhysicalVolume* DefineVolumes();

        // data members
        //
        static G4ThreadLocal G4GlobalMagFieldMessenger* fMagFieldMessenger;
        // magnetic field messenger
        G4MaterialPropertiesTable* mylarSurfaceMPT = nullptr;
        G4LogicalVolume* fcentelladorLV = nullptr;
        G4LogicalVolume* fcentellador2LV = nullptr;


        G4VPhysicalVolume* SiPMPV = nullptr; // the absorber physical volume
        G4VPhysicalVolume* SiPM2PV = nullptr;

        G4bool fCheckOverlaps = true; // option to activate checking of volumes overlaps
    };

    // inline functions

    inline const G4VPhysicalVolume* DetectorConstruction::GetSiPMPV() const {
        return SiPMPV;
    }

    inline const G4VPhysicalVolume* DetectorConstruction::GetSiPM2PV() const {
        return SiPM2PV;
    }

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif