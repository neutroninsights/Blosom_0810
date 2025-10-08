#include "DetectorConstruction.hh"

#include "G4Material.hh"
#include "G4NistManager.hh"

#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4PVReplica.hh"
#include "G4GlobalMagFieldMessenger.hh"
#include "G4AutoDelete.hh"

#include "G4GeometryManager.hh"

#include "G4PhysicalVolumeStore.hh"

#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"

#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"

#include "G4LogicalBorderSurface.hh"
#include "G4OpticalSurface.hh"
#include "G4SDManager.hh"
#include "G4MultiFunctionalDetector.hh"
#include "G4PSEnergyDeposit.hh"



namespace B4
{

	//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

	G4ThreadLocal
		G4GlobalMagFieldMessenger* DetectorConstruction::fMagFieldMessenger = nullptr;

	//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

	G4VPhysicalVolume* DetectorConstruction::Construct()
	{
		// Define materials
		DefineMaterials();

		// Define volumes
		return DefineVolumes();
	}

	//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

	void DetectorConstruction::DefineMaterials()
	{
		// Variables for custom definitions
		G4int ncomponents, natoms;
		G4double massfraction;

		G4double Vdens = 1.e-25 * g / cm3;
		G4double Vpres = 1.e-19 * pascal;
		G4double Vtemp = 0.1 * kelvin;
		// Lead material defined using NIST Manager
		auto nistManager = G4NistManager::Instance();
		// auto nistManager = G4NistManager::Instance();
		nistManager->FindOrBuildMaterial("G4_B");
		nistManager->FindOrBuildMaterial("G4_AIR");
		nistManager->FindOrBuildMaterial("G4_Ge");
		nistManager->FindOrBuildMaterial("G4_SODIUM_IODIDE");
		nistManager->FindOrBuildMaterial("G4_CONCRETE");
		nistManager->FindOrBuildMaterial("G4_Fe");
		nistManager->FindOrBuildElement("H");
		nistManager->FindOrBuildElement("C");
		nistManager->FindOrBuildElement("Cl");
		nistManager->FindOrBuildElement("O");
		nistManager->FindOrBuildMaterial("G4_O");
		nistManager->FindOrBuildElement("Mn"); //Manganeso
		nistManager->FindOrBuildElement("S"); //Azufre
		nistManager->FindOrBuildElement("Si"); //Silicio
		nistManager->FindOrBuildElement("Fe");
		nistManager->FindOrBuildElement("B");
		nistManager->FindOrBuildElement("P");
		nistManager->FindOrBuildElement("Ag");
		nistManager->FindOrBuildElement("Mo");
		nistManager->FindOrBuildElement("W");
		nistManager->FindOrBuildMaterial("Na");
		nistManager->FindOrBuildMaterial("G4_Mg");
		nistManager->FindOrBuildMaterial("G4_H");
		nistManager->FindOrBuildMaterial("G4_Si");
		nistManager->FindOrBuildMaterial("G4_Ca");
		nistManager->FindOrBuildMaterial("G4_SILICON_DIOXIDE");

		nistManager->FindOrBuildElement("N"); // Nitrógeno
		nistManager->FindOrBuildElement("Zn"); // Zinc


		auto H = G4Element::GetElement("H");
		auto C = G4Element::GetElement("C");
		auto Cl = G4Element::GetElement("Cl");
		auto O = G4Element::GetElement("O");
		auto Mn = G4Element::GetElement("Mn");
		auto S = G4Element::GetElement("S");
		auto Si = G4Element::GetElement("Si");
		auto Fe = G4Element::GetElement("Fe");
		auto B = G4Element::GetElement("B");
		auto N = G4Element::GetElement("N");
		auto Mg = G4Element::GetElement("Mg");
		auto Al = G4Element::GetElement("Al");
		auto Ca = G4Element::GetElement("Ca");
		auto K = G4Element::GetElement("K");
		auto P = G4Element::GetElement("P");
		auto Ag = G4Element::GetElement("Ag");
		auto Mo = G4Element::GetElement("Mo");
		auto W = G4Element::GetElement("W");
		auto Na = G4Element::GetElement("Na");
		auto air = G4Material::GetMaterial("G4_AIR");

		auto Zn = G4Element::GetElement("Zn");

		// Liquid argon material
		G4double a;  // mass of a mole;
		G4double z;  // z=mean number of protons;
		G4double density;
		new G4Material("liquidArgon", z = 18., a = 39.95 * g / mole, density = 1.390 * g / cm3);
		// The argon by NIST Manager is a gas with a different density

 // Vacuum
		auto vacuum = new G4Material("Galactic", z = 1., a = 1.01 * g / mole, density = universe_mean_density,
			kStateGas, 2.73 * kelvin, 3.e-18 * pascal);


		// water
		/*
		G4Element* H_h20 = new G4Element("TS_H_of_Water", "H", 1., 1.0079 * g / mole);
		G4Material* H2O = new G4Material("water", 1.0 * g / cm3, ncomponents = 2,
			kStateLiquid, 293 * kelvin, 1 * atmosphere);
		H2O->AddElement(H_h20, natoms = 2);
		H2O->AddElement(O, natoms = 1);
		H2O->GetIonisation()->SetMeanExcitationEnergy(78.0 * eV);
		*/
		nistManager->FindOrBuildMaterial("G4_WATER");
		auto H2O = G4Material::GetMaterial("G4_WATER");

		nistManager->FindOrBuildMaterial("G4_CONCRETE");
		// soil (H.Xue et al, 2020)
		G4Material* soil = new G4Material("soil", 1.64 * g / cm3, 9);
		soil->AddElement(H, 0.556 * perCent);
		soil->AddElement(O, 49.36 * perCent);
		soil->AddElement(K, 2.53 * perCent);
		soil->AddElement(Mg, 1.98 * perCent);
		soil->AddElement(Al, 7.80 * perCent);
		soil->AddElement(Si, 26.69 * perCent);
		soil->AddElement(Na, 2.75 * perCent);
		soil->AddElement(Ca, 3.51 * perCent);
		soil->AddElement(Fe, 4.83 * perCent);

		G4Material* soilWithWater = new G4Material("soilWithWater", 1.64 * g / cm3, 2);
		soilWithWater->AddMaterial(soil, 1.0);  // 90% del suelo original
		soilWithWater->AddMaterial(H2O, 0.0); // 10% de agua


		G4Element* He3 = new G4Element("Helium-3", "He3", 2., 3.016 * g / mole);
		// Material He-3
		density = 0.125 * g / cm3;  // Densidad del He-3 (aproximada)
		G4Material* He3Material = new G4Material("He3", density, 1);
		He3Material->AddElement(He3, 1);

		G4Material* BN = new G4Material("BN", 2.1 * g / cm3, 2);
		BN->AddElement(B, 50 * perCent);
		BN->AddElement(N, 50 * perCent);

		G4Material* ZnS = new G4Material("ZnS", 4.1 * g / cm3, 2);
		ZnS->AddElement(Zn, 50 * perCent);
		ZnS->AddElement(S, 50 * perCent);

		G4Material* ZnS_Ag = new G4Material("ZnS_Ag", 4.1 * g / cm3, 2);
		ZnS_Ag->AddMaterial(ZnS, 0.99); // 95% de ZnS
		ZnS_Ag->AddElement(Ag, 0.01); // 5% de plata

		G4Material* kraton = new G4Material("Kraton", 0.9 * g / cm3, 2);
		kraton->AddElement(C, 0.85); // 85% de carbono
		kraton->AddElement(H, 0.15); // 15% de hidrógeno

		G4Material* centellador = new G4Material("centellador", 2.74 * g / cm3, 3);
		centellador->AddMaterial(ZnS_Ag, 0.7273); // 72.73% de ZnS dopado con plata
		centellador->AddMaterial(kraton, 0.0909); // 9.09% de Kraton
		centellador->AddMaterial(BN, 0.1818); // 18.18% de BN

		//Fibra WSL (Wavelength Shifting Fiber) -> Kuraray Y-11[300]
		//Núcleo de poliestireno, recubrimiento de PMMA y fluoruro 
		G4Material* polystyrene = new G4Material("polystyrene", 1.05 * g / cm3, 2);
		polystyrene->AddElement(C, 8); // 8 átomos de carbono
		polystyrene->AddElement(H, 8); // 8 átomos de hidrógeno

		//Mylar Reflective Foil -> Capa reflectante bajo el centellador para reflejar la luz emitida hacia las fibras
		G4Material* mylar = new G4Material("mylar", 1.39 * g / cm3, 3);
		mylar->AddElement(C, 10); // 10 átomos de carbono
		mylar->AddElement(H, 8); // 8 átomos de hidrógeno
		mylar->AddElement(O, 4); // 4 átomos de oxígeno

		//HDPE (High-Density Polyethylene) -> Cubre el detector de neutrones rapidos para moderarlos a térmicos
		G4Material* HDPE = new G4Material("HDPE", 0.95 * g / cm3, 2);
		HDPE->AddElement(C, 1); // 2 átomos de carbono
		HDPE->AddElement(H, 2); // 4 átomos de hidrógeno

		//ALUMINIO 
		G4Material* aluminio = new G4Material("aluminio", 2.7 * g / cm3, 1);
		aluminio->AddElement(Al, 1); // 1 átomo de aluminio

		G4Material* SiPM = new G4Material("SiPM", 2.33 * g / cm3, 1);
		SiPM->AddElement(Si, 1); // 1 átomo de silicio

		//WLSfiber PMMA 
		G4Material* fPMMA = new G4Material("PMMA", 1.19 * g / cm3, 3);
		fPMMA->AddElement(C, 5); // 5 átomos de carbono
		fPMMA->AddElement(H, 8); // 8 átomos de hidrógeno
		fPMMA->AddElement(O, 2); // 2 átomos de oxígeno

		// Cladding de la fibra de WLS
		G4Material* fPethylene = new G4Material("Pethylene", 1.20 * g / cm3, 2);
		fPethylene->AddElement(C, 2); // 2 átomos de carbono
		fPethylene->AddElement(H, 4); // 4 átomos de hidrógeno

		//Double Cladding (fluorinated polyethylene)
		G4Material* fFPethylene = new G4Material("FPethylene", 1.40 * g / cm3, 2);
		fFPethylene->AddElement(C, 2); // 2 átomos de carbono
		fFPethylene->AddElement(H, 4); // 4 átomos de hidrógeno


		std::vector<G4double> energy = {
		 2.00 * eV, 2.03 * eV, 2.06 * eV, 2.09 * eV, 2.12 * eV, 2.15 * eV, 2.18 * eV,
		 2.21 * eV, 2.24 * eV, 2.27 * eV, 2.30 * eV, 2.33 * eV, 2.36 * eV, 2.39 * eV,
		 2.42 * eV, 2.45 * eV, 2.48 * eV, 2.51 * eV, 2.54 * eV, 2.57 * eV, 2.60 * eV,
		 2.63 * eV, 2.66 * eV, 2.69 * eV, 2.72 * eV, 2.75 * eV, 2.78 * eV, 2.81 * eV,
		 2.84 * eV, 2.87 * eV, 2.90 * eV, 2.93 * eV, 2.96 * eV, 2.99 * eV, 3.02 * eV,
		 3.05 * eV, 3.08 * eV, 3.11 * eV, 3.14 * eV, 3.17 * eV, 3.20 * eV, 3.23 * eV,
		 3.26 * eV, 3.29 * eV, 3.32 * eV, 3.35 * eV, 3.38 * eV, 3.41 * eV, 3.44 * eV,
		 3.47 * eV
		};

		std::vector<G4double> energySmall = { 2.0 * eV, 3.47 * eV };

		//--------------------------------------------------
		// Air
		//--------------------------------------------------
   // Optical properties // --------------------------------------------------------

	// Air & vacuum
		auto air_mpt = new G4MaterialPropertiesTable();
		air_mpt->AddProperty("RINDEX", "Air");
		air->SetMaterialPropertiesTable(air_mpt);
		vacuum->SetMaterialPropertiesTable(air_mpt);

		// Detection material
		const G4int nScint = 10;
		G4double photonEnergyScint[nScint] = {
		  2.34 * eV, 2.43 * eV, 2.53 * eV, 2.64 * eV, 2.70 * eV,
		  2.75 * eV, 2.82 * eV, 2.88 * eV, 2.95 * eV, 3.02 * eV
		};
		G4double SpectrumScint[nScint] = {
		  0.05, 0.15, 0.40, 0.65, 0.85,
		  1.00, 0.90, 0.65, 0.30, 0.10
		};
		G4double rIndexScint[nScint] = {
		  2.356, 2.356, 2.356, 2.356, 2.356,
		  2.356, 2.356, 2.356, 2.356, 2.356
		};
		G4double absLengthScint[nScint] = {
		  0.5 * mm, 0.5 * mm, 0.5 * mm, 0.5 * mm, 0.5 * mm,
		  0.5 * mm, 0.5 * mm, 0.5 * mm, 0.5 * mm, 0.5 * mm
		};
		auto EJ600_mpt = new G4MaterialPropertiesTable();
		EJ600_mpt->AddProperty("SCINTILLATIONCOMPONENT1", photonEnergyScint, SpectrumScint, nScint);
		EJ600_mpt->AddProperty("RINDEX", photonEnergyScint, rIndexScint, nScint);
		EJ600_mpt->AddConstProperty("SCINTILLATIONYIELD", 51000. / MeV); //51000
		EJ600_mpt->AddConstProperty("SCINTILLATIONYIELD1", 1.0);
		EJ600_mpt->AddConstProperty("SCINTILLATIONTIMECONSTANT1", 200. * ns);
		EJ600_mpt->AddProperty("ABSLENGTH", photonEnergyScint, absLengthScint, nScint);
		EJ600_mpt->AddConstProperty("RESOLUTIONSCALE", 1.0);
		centellador->SetMaterialPropertiesTable(EJ600_mpt);

		// WSF (general)
		/*
		const G4int nWSF = 6;
		G4double photonEnergyWSF[nWSF] = {
		  2.34 * eV, 2.43 * eV, 2.53 * eV, 2.70 * eV, 2.75 * eV, 2.82 * eV
		};
		G4double emitWSF[nWSF] = {
		  0.8, 1.0, 0.9, 0.6, 0.3, 0.1
		};
		G4double absLengthWSF[nWSF] = {
		  4.0 * m, 4.0 * m, 4.0 * m, 4.0 * m, 4.0 * m, 4.0 * m
		};
		G4double rIndexWSF[nWSF] = {
		  1.60, 1.60, 1.60, 1.60, 1.60, 1.60
		};
		*/
		const G4int nWSF = 26;
		G4double photonEnergyWSF[nWSF] = {
			2.07 * eV, 2.10 * eV, 2.14 * eV, 2.17 * eV, 2.21 * eV, 2.26 * eV, 2.29 * eV, 2.34 * eV,
			2.38 * eV, 2.43 * eV, 2.48 * eV, 2.53 * eV, 2.58 * eV, 2.63 * eV, 2.70 * eV,
			2.77 * eV, 2.82 * eV, 2.88 * eV, 2.94 * eV, 3.02 * eV, 3.09 * eV, 3.18 * eV,
			3.26 * eV, 3.35 * eV, 3.44 * eV, 3.55 * eV
		};
		G4double emitWSF[nWSF] = {
			0.01, 0.01, 0.02, 0.05, 0.1, 0.16, 0.24,
			0.29, 0.35, 0.44, 0.67, 0.99, 0.88, 0.56,
			0.06, 0.00, 0.00, 0.00, 0.00, 0.00, 0.00,
			0.00, 0.00, 0.00, 0.00, 0.00
		};
		G4double absLengthWSF[nWSF] = {
			4.00 * m, 4.00 * m, 4.00 * m, 4.00 * m, 4.00 * m, 4.00 * m, 4.00 * m,
			4.00 * m, 4.00 * m, 4.00 * m, 4.00 * m, 4.00 * m, 4.00 * m, 4.00 * m,
			4.00 * m, 1.00 * mm, 1.00 * mm, 1.00 * cm, 1.00 * mm, 1.00 * cm, 5.00 * cm,
			10.0 * cm, 1.00 * m, 1.00 * m, 4.00 * m, 4.00 * m
		};
		G4double rIndexWSF[nWSF] = {
		  1.60, 1.60, 1.60, 1.60, 1.60, 1.60, 1.60,
		  1.60, 1.60, 1.60, 1.60, 1.60, 1.60, 1.60,
		  1.60, 1.60, 1.60, 1.60, 1.60, 1.60, 1.60,
		  1.60, 1.60, 1.60, 1.60, 1.60
		};
		G4double wlsTimeConstant = 12. * ns;
		auto WSF_mpt = new G4MaterialPropertiesTable();
		WSF_mpt->AddProperty("WLSCOMPONENT", photonEnergyWSF, emitWSF, nWSF);
		WSF_mpt->AddProperty("WLSABSLENGTH", photonEnergyWSF, absLengthWSF, nWSF);
		WSF_mpt->AddConstProperty("WLSTIMECONSTANT", wlsTimeConstant);
		WSF_mpt->AddProperty("RINDEX", photonEnergyWSF, rIndexWSF, nWSF);
		polystyrene->SetMaterialPropertiesTable(WSF_mpt);

		// sensor
		const G4int nSiPM = 6;
		G4double photonEnergySiPM[nSiPM] = {
		  2.07 * eV, // 600 nm
		  2.34 * eV, // 530 nm
		  2.64 * eV, // 470 nm
		  2.75 * eV, // 450 nm
		  2.95 * eV, // 420 nm
		  3.10 * eV  // 400 nm
		};
		G4double QE_SiPM[nSiPM] = {
		  0.25,  // 600 nm
		  0.35,  // 530 nm
		  0.45,  // 470 nm
		  0.48,  // 450 nm
		  0.50,  // 420 nm (máximo)
		  0.45   // 400 nm
		};
		G4double rIndexSiPM[nSiPM] = {
		  3.4, 3.4, 3.4, 3.4, 3.4, 3.4
		};
		auto SiPM_mpt = new G4MaterialPropertiesTable();
		SiPM_mpt->AddProperty("RINDEX", photonEnergySiPM, rIndexSiPM, nSiPM);
		SiPM_mpt->AddProperty("EFFICIENCY", photonEnergySiPM, QE_SiPM, nSiPM);
		SiPM->SetMaterialPropertiesTable(SiPM_mpt);

		// mylar & Al
		const G4int nAl = 6;
		G4double photonEnergyAl[nAl] = {
		  2.07 * eV, // 600 nm
		  2.34 * eV, // 530 nm
		  2.64 * eV, // 470 nm
		  2.75 * eV, // 450 nm
		  2.95 * eV, // 420 nm
		  3.10 * eV  // 400 nm
		};
		G4double rIndexAl[nAl] = {
		  1.373, 1.373, 1.373, 1.373, 1.373, 1.373
		};
		auto Al_mtp = new G4MaterialPropertiesTable();
		Al_mtp->AddProperty("RINDEX", photonEnergyAl, rIndexAl, nAl);
		aluminio->SetMaterialPropertiesTable(Al_mtp);
		mylar->SetMaterialPropertiesTable(Al_mtp);




		// Print materials
		G4cout << *(G4Material::GetMaterialTable()) << G4endl;

	}

	//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

	G4VPhysicalVolume* DetectorConstruction::DefineVolumes()
	{

		// Get materials
		auto defaultMaterial = G4Material::GetMaterial("Galactic");
		auto air = G4Material::GetMaterial("G4_AIR");
		auto gapMaterial = G4Material::GetMaterial("liquidArgon");
		auto soil = G4Material::GetMaterial("soil");
		auto He3 = G4Material::GetMaterial("He3");
		auto soilWithWater = G4Material::GetMaterial("soilWithWater");


		//Materiales necesarios para el detector de neutrones
		auto BN = G4Material::GetMaterial("BN");
		auto ZnS = G4Material::GetMaterial("ZnS");
		auto ZnS_Ag = G4Material::GetMaterial("ZnS_Ag");
		auto centellador = G4Material::GetMaterial("centellador");
		auto polystyrene = G4Material::GetMaterial("polystyrene");
		auto mylar = G4Material::GetMaterial("mylar");
		auto HDPE = G4Material::GetMaterial("HDPE");
		auto aluminio = G4Material::GetMaterial("aluminio");
		auto silicon = G4Material::GetMaterial("G4_Si");
		auto sio2 = G4Material::GetMaterial("G4_SILICON_DIOXIDE");
		auto si = G4Material::GetMaterial("SiPM");
		auto fiberCore = G4Material::GetMaterial("PMMA");
		auto cladding = G4Material::GetMaterial("Pethylene");
		auto SiPM = G4Material::GetMaterial("SiPM");



		//--------------------------------------------------
		// World
		//--------------------------------------------------

		auto worldS
			= new G4Box("World", 1.5 * m, 1.5 * m, 1.5 * m); // its size

		auto worldLV
			= new G4LogicalVolume(
				worldS,           // its solid
				air,  // its material
				"World");         // its name

		auto worldPV = new G4PVPlacement(nullptr,  // no rotation
			G4ThreeVector(),                         // at (0,0,0)
			worldLV,                                 // its logical volume
			"World",                                 // its name
			nullptr,                                 // its mother  volume
			false,                                   // no boolean operation
			0,                                       // copy number
			fCheckOverlaps);                         // checking overlaps


		//--------------------------------------------------
		// Suelo
		//--------------------------------------------------
		// Tamaño del suelo
		/*
		auto SoilS = new G4Box("Soil", 1.0 * m, 1 * m, 1.0 * m);
		auto SoilLV = new G4LogicalVolume(SoilS, soilWithWater, "Soil");
		auto SoilPV = new G4PVPlacement(nullptr, G4ThreeVector(0, 0, 0.0* m), SoilLV, "Soil", worldLV, false, 0);

		
		//--------------------------------------------------
		// Superficie óptica entre fibra y SiPM
		//--------------------------------------------------
		auto fiberToSiPMSurface = new G4OpticalSurface("FiberToSiPMSurface");
		fiberToSiPMSurface->SetType(dielectric_dielectric);
		fiberToSiPMSurface->SetModel(unified);
		fiberToSiPMSurface->SetFinish(polished);

		// Propiedades ópticas: eficiencia 100%, sin reflectividad
		auto sipmMPT = new G4MaterialPropertiesTable();
		std::vector<G4double> photonEnergyVec = { 2.0 * eV, 3.5 * eV };
		std::vector<G4double> efficiencyVec = { 1.0, 1.0 };
		std::vector<G4double> reflectivityVec = { 0.0, 0.0 };

		sipmMPT->AddProperty("EFFICIENCY", photonEnergyVec, efficiencyVec);
		sipmMPT->AddProperty("REFLECTIVITY", photonEnergyVec, reflectivityVec);
		fiberToSiPMSurface->SetMaterialPropertiesTable(sipmMPT);
		*/


		// Optical properties // --------------------------------------------------------
		auto wsfSurf = new G4OpticalSurface("wsfSurf");
		wsfSurf->SetType(dielectric_dielectric);
		wsfSurf->SetModel(unified);
		wsfSurf->SetFinish(polished);

		auto mylarSurf = new G4OpticalSurface("mylSurf");
		mylarSurf->SetType(dielectric_dielectric);
		mylarSurf->SetModel(unified);
		mylarSurf->SetFinish(polished);

		const G4int nOptic = 6;
		G4double photonEnergy[nOptic] = {
		  2.07 * eV, 2.34 * eV, 2.64 * eV, 2.75 * eV, 2.95 * eV, 3.10 * eV
		};
		G4double wsfRefl[nOptic] = { 0., 0., 0., 0., 0., 0. };
		G4double mylarRefl[nOptic] = { 0.90, 0.90, 0.89, 0.88, 0.87, 0.86 };
		G4double SiPMeff[nOptic] = { 0.25, 0.35, 0.45, 0.48, 0.50, 0.45 };

		auto wsfS_mtp = new G4MaterialPropertiesTable();
		wsfS_mtp->AddProperty("REFLECTIVITY", photonEnergy, wsfRefl, nOptic);
		//wsfSurf->SetMaterialPropertiesTable(wsfS_mtp);

		auto mylarS_mtp = new G4MaterialPropertiesTable();
		mylarS_mtp->AddProperty("REFLECTIVITY", photonEnergy, mylarRefl, nOptic);
		mylarSurf->SetMaterialPropertiesTable(mylarS_mtp);

		/*
		//--------------------------------------------------
		// Cilindro externo de aluminio 
		//--------------------------------------------------
		
		G4double outer_radius = 10. * cm;
		G4double inner_radius = 0.0 * cm;
		G4double height = 55. / 2 * cm;
		auto detectorS = new G4Tubs("Detector", inner_radius, outer_radius, height, 0. * deg, 360. * deg);
		auto detectorLV = new G4LogicalVolume(detectorS, aluminio, "Detector");
		auto rotation = new G4RotationMatrix();
		rotation->rotateX(90. * deg); // Rotar el cilindro 90 grados en el eje X
		auto detectorPV = new G4PVPlacement(rotation, G4ThreeVector(0.0, 0.0, 0.0), detectorLV, "Detector", worldLV, false, 0);
		*/
		//--------------------------------------------------
		// Moderador de HDPE
		//--------------------------------------------------
		
		G4double out_radius2 = 115.0 * mm;
		G4double in_radius2 = 55.0 * mm;
		G4double h2 = 55. / 2 * cm;
		auto hdpeS = new G4Tubs("hdpe", in_radius2, out_radius2, h2, 0. * deg, 360. * deg);
		auto hdpeLV = new G4LogicalVolume(hdpeS, HDPE, "hdpe");
		auto hdpePV = new G4PVPlacement(nullptr, G4ThreeVector(0.0, 0.0, 0), hdpeLV, "hdpe", worldLV, false, 0);
		

		//Mylar
		auto mylarS = new G4Tubs("mylar", 54.75 * mm, 55.0 * mm, 25*cm, 0. * deg, 360. * deg);
		auto mylarLV = new G4LogicalVolume(mylarS, mylar, "mylar");
		auto mylarPV = new G4PVPlacement(nullptr, G4ThreeVector(0.0, 0.0, 0), mylarLV, "mylar", worldLV, false, 0);
		

		//--------------------------------------------------
		// Centellador 1
		//--------------------------------------------------
		auto centellador1S = new G4Tubs("Centellador", 54.25 * mm, 54.75 * mm, 50.0 / 2 * cm, 0. * deg, 360. * deg);
		auto centellador1LV = new G4LogicalVolume(centellador1S, centellador, "Centellador");
		auto centellador1PV = new G4PVPlacement(nullptr, G4ThreeVector(0, 0 * mm, -0 * cm), centellador1LV, "Centellador", worldLV, false, 0, fCheckOverlaps);


		//--------------------------------------------------
	   // Fibras 1
	   //--------------------------------------------------
		G4double fiberRadiusCore = 0.4* mm;
		G4double fiberRadiusClad = fiberRadiusCore + 0.1 * mm;
		G4double fiberHalfLength = 25. * cm;

		// Colocación de fibras en anillo
		G4int nFibers = 330;
		auto fiberS = new G4Tubs("Fiber", 0.0, 0.5 * mm, fiberHalfLength, 0., 360. * deg);
		auto fiberLV = new G4LogicalVolume(fiberS, polystyrene, "Fiber");

		
		G4double placementRadius = 53.75 * mm; // Radio de colocación de las fibras
		for (int i = 0; i < nFibers; i++) {
			double angle = (2.0 * CLHEP::pi * i) / nFibers;
			double x = placementRadius * std::cos(angle);
			double z = placementRadius * std::sin(angle);
			double y = 0.0;

			G4ThreeVector fiberCladPos(x, z, y);
			auto rot = new G4RotationMatrix();

			// Colocar la fibra entera en el anillo
			auto fiberPV = new G4PVPlacement(rot, fiberCladPos, fiberLV, "Fiber", worldLV, false, i, fCheckOverlaps);
			fibers.push_back({ 1 ,i ,fiberCladPos ,0 });
			auto fLwsfSurf = new G4LogicalBorderSurface("WSF_det", fiberPV, worldPV, wsfSurf);
		}
		
		
		//--------------------------------------------------
		// Centellador 2
		//--------------------------------------------------
		auto centellador2S = new G4Tubs("Centellador", 52.75 * mm, 53.25 * mm, 50.0 / 2 * cm, 0. * deg, 360. * deg);
		auto centellador2LV = new G4LogicalVolume(centellador2S, centellador, "Centellador");
		auto centellador2PV = new G4PVPlacement(nullptr, G4ThreeVector(0, 0 * mm, -0 * cm), centellador2LV, "Centellador", worldLV, false, 0, fCheckOverlaps);
		
		//--------------------------------------------------
	   // Fibras 1
	   //--------------------------------------------------
		// Colocación de fibras en anillo
		G4int nFibers2 = 328;
		auto fiber2S = new G4Tubs("Fiber", 0.0, 0.5 * mm, fiberHalfLength, 0., 360. * deg);
		auto fiber2LV = new G4LogicalVolume(fiber2S, polystyrene, "Fiber");

		G4double placementRadius2 = 52.25 * mm; // Radio de colocación de las fibras
		for (int i = 0; i < nFibers2; i++) {
			double angle2 = (2.0 * CLHEP::pi * i) / nFibers2;
			double x = placementRadius2 * std::cos(angle2);
			double z = placementRadius2 * std::sin(angle2);
			double y = 0.0;

			G4ThreeVector fiberCladPos(x, z, y);
			auto rot = new G4RotationMatrix();

			// Colocar la fibra entera en el anillo
			auto fiber2PV = new G4PVPlacement(rot, fiberCladPos, fiber2LV, "Fiber", worldLV, false, i, fCheckOverlaps);
			fibers.push_back({ 2 ,i ,fiberCladPos ,0 });
			auto fLwsfSurf = new G4LogicalBorderSurface("WSF_det", fiber2PV, worldPV, wsfSurf);
		}
		

		// Centellador 3
		//auto centellador3S = new G4Tubs("Centellador", 50.75 * mm, 51.75 * mm, 50.0 / 2 * cm, 0. * deg, 360. * deg);
		auto centellador3S = new G4Tubs("Centellador", 50.75 * mm, 51.75 * mm, 50.0 / 2 * cm, 0. * deg, 360. * deg);
		auto centellador3LV = new G4LogicalVolume(centellador3S, centellador, "Centellador");
		auto centellador3PV = new G4PVPlacement(nullptr, G4ThreeVector(0, 0 * mm, -0 * cm), centellador3LV, "Centellador", worldLV, false, 0, fCheckOverlaps);
		
		/*
		auto mylar2S = new G4Tubs("mylar", 50.55 * mm, 50.75 * mm, 25 * cm, 0. * deg, 360. * deg);
		auto mylar2LV = new G4LogicalVolume(mylar2S, mylar, "mylar");
		auto mylar2PV = new G4PVPlacement(nullptr, G4ThreeVector(0.0, 0.0, 0), mylar2LV, "mylar", worldLV, false, 0);
		*/
		
		//--------------------------------------------------
	   // Fibras 3
	   //--------------------------------------------------
		// Colocación de fibras en anillo
		G4int nFibers3 = 315;
		auto fiber3S = new G4Tubs("Fiber", 0.0, 0.5 * mm, fiberHalfLength, 0., 360. * deg);
		auto fiber3LV = new G4LogicalVolume(fiber3S, polystyrene, "Fiber");
		
		auto sipmS = new G4Tubs("SiPM", 49.75 * mm, 54.25 * mm, 2 * mm, 0., 360. * deg);
		auto sipmLV = new G4LogicalVolume(sipmS, SiPM, "SiPM");
		auto sipmPV = new G4PVPlacement(nullptr, G4ThreeVector(0, 0, fiberHalfLength + 2.01 * mm), sipmLV, "SiPM", worldLV, false, 0, fCheckOverlaps);
		

		G4double placementRadius3 = 50.25 * mm; // Radio de colocación de las fibras
		for (int i = 0; i < nFibers3; i++) {
			double angle3 = (2.0 * CLHEP::pi * i) / nFibers3;
			double x = placementRadius3 * std::cos(angle3);
			double z = placementRadius3 * std::sin(angle3);
			double y = 0.0;

			G4ThreeVector fiberCladPos(x, z, y);
			auto rot = new G4RotationMatrix();

			// Colocar la fibra entera en el anillo
			auto fiber3PV = new G4PVPlacement(rot, fiberCladPos, fiber3LV, "Fiber", worldLV, false, i, fCheckOverlaps);
			fibers.push_back({ 3 ,i ,fiberCladPos ,0 });
			auto fLwsfSurf = new G4LogicalBorderSurface("WSF_det", fiber3PV, worldPV, wsfSurf);
		}
		
		auto sipmS_2 = new G4Tubs("SiPM", 49.75 * mm, 54.25 * mm, 2 * mm, 0., 360. * deg);
		auto sipmLV_2 = new G4LogicalVolume(sipmS_2, SiPM, "SiPM");
		auto sipmPV_2 = new G4PVPlacement(nullptr, G4ThreeVector(0, 0, -fiberHalfLength - 2.01 * mm), sipmLV_2, "SiPM", worldLV, false, 0, fCheckOverlaps);
		
		// Centellador 4
		auto centellador4S = new G4Tubs("Centellador", 48.75 * mm, 49.75 * mm, 50.0 / 2 * cm, 0. * deg, 360. * deg);
		auto centellador4LV = new G4LogicalVolume(centellador4S, centellador, "Centellador");
		auto centellador4PV = new G4PVPlacement(nullptr, G4ThreeVector(0, 0 * mm, -0 * cm), centellador4LV, "Centellador", worldLV, false, 0, fCheckOverlaps);

		auto mylar2S = new G4Tubs("mylar", 48.5 * mm, 48.75 * mm, 25 * cm, 0. * deg, 360. * deg);
		auto mylar2LV = new G4LogicalVolume(mylar2S, mylar, "mylar");
		auto mylar2PV = new G4PVPlacement(nullptr, G4ThreeVector(0.0, 0.0, 0), mylar2LV, "mylar", worldLV, false, 0, fCheckOverlaps);


		mylarLV->SetVisAttributes(G4VisAttributes(G4Colour(1.0, 1.0, 0.0))); // Color amarillo para el mylar
		mylar2LV->SetVisAttributes(G4VisAttributes(G4Colour(1.0, 1.0, 0.0))); // Color amarillo para el mylar
        centellador1LV->SetVisAttributes(G4VisAttributes(G4Colour(0.0, 1.0, 0.0))); // Color verde para el centellador
        centellador2LV->SetVisAttributes(G4VisAttributes(G4Colour(0.0, 1.0, 0.0))); // Color verde para el centellador
		centellador3LV->SetVisAttributes(G4VisAttributes(G4Colour(0.0, 1.0, 0.0))); // Color verde para el centellador
		centellador4LV->SetVisAttributes(G4VisAttributes(G4Colour(0.0, 1.0, 0.0))); // Color verde para el centellador
		fiberLV->SetVisAttributes(G4VisAttributes(G4Colour(0.0, 0.0, 1.0))); // Color azul para las fibras
		fiber2LV->SetVisAttributes(G4VisAttributes(G4Colour(0.0, 0.0, 1.0))); // Color azul para las fibras
		fiber3LV->SetVisAttributes(G4VisAttributes(G4Colour(0.0, 0.0, 1.0))); // Color azul para las fibras
		//sipmLV->SetVisAttributes(G4VisAttributes(G4Colour(1.0, 0.0, 0.0))); // Color rojo para el SiPM
		//sipmLV_2->SetVisAttributes(G4VisAttributes(G4Colour(1.0, 0.0, 0.0))); // Color rojo para el SiPM
		//worldLV->SetVisAttributes(G4VisAttributes(G4Colour(1.0, 0.0, 0.0))); // Color rojo para el SiPM
		//hdpeLV->SetVisAttributes(G4VisAttributes(G4Colour(1.0, 0.0, 0.0))); // Color rojo para el SiPM
        worldLV->SetVisAttributes(G4VisAttributes::GetInvisible());
		//hdpeLV->SetVisAttributes(G4VisAttributes::GetInvisible());

        return worldPV;
    }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    void DetectorConstruction::ConstructSDandField() {
        auto sdManager = G4SDManager::GetSDMpointer();
		/*
        // Crear el único Sensitive Detector personalizado
        auto scintSD = new ScintillatorSD("SiPM");
        sdManager->AddNewDetector(scintSD);

        // Asignar el SD a todos los volúmenes lógicos llamados "Centellador"
        auto lvStore = G4LogicalVolumeStore::GetInstance();
		
		
        for (auto lv : *lvStore) {
            if (lv->GetName() == "SiPM") {
                lv->SetSensitiveDetector(scintSD);
            }
        }
		*/
    }
}
