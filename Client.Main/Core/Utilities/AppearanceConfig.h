#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

using namespace Client::Main::Models;
using namespace MUnique::OpenMU::Network::Packets;

private:
namespace *Client;

class AppearanceConfig
{
private:
	PlayerClass PlayerClass = getPlayerClass()::DarkWizard;
	unsigned char Pose = 0;
	unsigned char LeftHandItemIndex = 0xFF;
	unsigned char LeftHandItemGroup = 0;
	unsigned char LeftHandItemLevel = 0;
	bool LeftHandExcellent = false;
	bool LeftHandAncient = false;
	unsigned char RightHandItemIndex = 0xFF;
	unsigned char RightHandItemGroup = 0;
	unsigned char RightHandItemLevel = 0;
	bool RightHandExcellent = false;
	bool RightHandAncient = false;
	int HelmItemIndex = 0xFFFF;
	int HelmItemLevel = 0;
	bool HelmExcellent = false;
	bool HelmAncient = false;
	int ArmorItemIndex = 0xFFFF;
	int ArmorItemLevel = 0;
	bool ArmorExcellent = false;
	bool ArmorAncient = false;
	int PantsItemIndex = 0xFFFF;
	int PantsItemLevel = 0;
	bool PantsExcellent = false;
	bool PantsAncient = false;
	int GlovesItemIndex = 0xFFFF;
	int GlovesItemLevel = 0;
	bool GlovesExcellent = false;
	bool GlovesAncient = false;
	int BootsItemIndex = 0xFFFF;
	int BootsItemLevel = 0;
	bool BootsExcellent = false;
	bool BootsAncient = false;
	unsigned char Pet = 0;
	WingAppearance WingInfo = WingAppearance(0, 0);
	bool HasDarkHorse = false;
	bool HasFenrir = false;
	bool HasGoldFenrir = false;
	bool HasBlackFenrir = false;
	bool HasBlueFenrir = false;
	bool HasDinorant = false;
	bool HasImp = false;
	bool HasUnicorn = false;
	bool HasSkeleton = false;
	bool HasRudolph = false;
	bool HasSpiritOfGuardian = false;
	short RidingVehicle = 0;

public:
	PlayerClass getPlayerClass() const;
	void setPlayerClass(PlayerClass value);
	unsigned char getPose() const;
	void setPose(unsigned char value);


	// LEFT HAND
	unsigned char getLeftHandItemIndex() const;
	void setLeftHandItemIndex(unsigned char value);
	unsigned char getLeftHandItemGroup() const;
	void setLeftHandItemGroup(unsigned char value);
	unsigned char getLeftHandItemLevel() const;
	void setLeftHandItemLevel(unsigned char value);
	bool getLeftHandExcellent() const;
	void setLeftHandExcellent(bool value);
	bool getLeftHandAncient() const;
	void setLeftHandAncient(bool value);

	// RIGHT HAND
	unsigned char getRightHandItemIndex() const;
	void setRightHandItemIndex(unsigned char value);
	unsigned char getRightHandItemGroup() const;
	void setRightHandItemGroup(unsigned char value);
	unsigned char getRightHandItemLevel() const;
	void setRightHandItemLevel(unsigned char value);
	bool getRightHandExcellent() const;
	void setRightHandExcellent(bool value);
	bool getRightHandAncient() const;
	void setRightHandAncient(bool value);

	// HELM
	int getHelmItemIndex() const;
	void setHelmItemIndex(int value);
	int getHelmItemLevel() const;
	void setHelmItemLevel(int value);
	bool getHelmExcellent() const;
	void setHelmExcellent(bool value);
	bool getHelmAncient() const;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
