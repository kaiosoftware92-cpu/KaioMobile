#include "TestAnimationScene.h"
#include "../Controls/UI/SelectOptionControl.h"
#include "../Controls/UI/OptionPickerControl.h"
#include "../Controls/UI/LabelButton.h"
#include "../Objects/Vehicle/VehicleDefinition.h"
#include "../Core/Utilities/AppearanceConfig.h"

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Vehicle;
using namespace Client::Main::Worlds;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace MUnique::OpenMU::Network::Packets;

TestAnimationScene::TestAnimationUiState TestAnimationScene::getUiState() const
{
	return _uiState;
}

void TestAnimationScene::setUiState(TestAnimationUiState value)
{
	if (_uiState == value)
	{
		return;
	}
	_uiState = value;
	RefreshUI();
	// TODO: refresh
}

int TestAnimationScene::getWing() const
{
	return wing;
}

void TestAnimationScene::setWing(int value)
{
	wing = value;
}

int TestAnimationScene::getLeftHand() const
{
	return leftHand;
}

void TestAnimationScene::setLeftHand(int value)
{
	leftHand = value;
}

int TestAnimationScene::getRightHand() const
{
	return rightHand;
}

void TestAnimationScene::setRightHand(int value)
{
	rightHand = value;
}

int TestAnimationScene::getPet() const
{
	return pet;
}

void TestAnimationScene::setPet(int value)
{
	pet = value;
}

int TestAnimationScene::getArmorSet() const
{
	return armorSet;
}

void TestAnimationScene::setArmorSet(int value)
{
	armorSet = value;
}

std::vector<SelectOptionControl*> TestAnimationScene::getOptionPickers() const
{
	return std::vector<SelectOptionControl*> {_selectCharacterClassOptionControl, _selectArmorOptionControl, _selectLeftHandOptionControl, _selectRightHandOptionControl, _selectWingOptionControl, _selectPetOptionControl, _selectVehicleOptionControl, _selectItemLevelOptionControl, _selectItemTypeOptionControl};
}

get
{
	if (!_selectCharacterClassOptionControl->getValue())
	{
		return nullptr;
	}
	int armorSetIndex = _selectArmorOptionControl->getValue() ? Armors.ElementAt(_selectArmorOptionControl->getValue().value()->second)->Id : 0xFFFF;
	ItemDefinition *leftHand = _selectLeftHandOptionControl->getValue() ? Weapons.ElementAt(_selectLeftHandOptionControl->getValue().value()->second) : nullptr;
	int tempVar = leftHand.getId();
	int leftHandItemIndex = leftHand == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : 0xff;
	int tempVar2 = leftHand.getGroup();
	int leftHandItemGroupIndex = leftHand == nullptr ? nullptr : (tempVar2 != nullptr) ? tempVar2 : 0xff;
	ItemDefinition *rightHand = _selectRightHandOptionControl->getValue() ? Weapons.ElementAt(_selectRightHandOptionControl->getValue().value()->second) : nullptr;
	int tempVar3 = rightHand.getId();
	int rightHandItemIndex = rightHand == nullptr ? nullptr : (tempVar3 != nullptr) ? tempVar3 : 0xff;
	int tempVar4 = rightHand.getGroup();
	int rightHandItemGroupIndex = rightHand == nullptr ? nullptr : (tempVar4 != nullptr) ? tempVar4 : 0xff;
	ItemDefinition *wing = _selectWingOptionControl->getValue() ? Wings.ElementAt(_selectWingOptionControl->getValue().value()->second) : nullptr;
	short wingIndex = -1;
	if (wing != nullptr)
	{
		wingIndex = static_cast<short>(wing->getId());
	}
	short vehicleIndex = -1;
	VehicleDefinition *vehicle = _selectVehicleOptionControl->getValue() ? Vehicles.ElementAt(_selectVehicleOptionControl->getValue().value()->second) : nullptr;
	if (vehicle != nullptr)
	{
		vehicleIndex = static_cast<short>(vehicle->getId());
	}
	AppearanceConfig *tempVar5 = new AppearanceConfig();
	tempVar5->setPlayerClass(static_cast<PlayerClass>(_selectCharacterClassOptionControl->getValue().value()->second));
	tempVar5->setHelmItemIndex(armorSetIndex);
	tempVar5->setHelmItemLevel(itemLevel);
	tempVar5->setHelmExcellent(itemType == ItemType::Excellent);
	tempVar5->setHelmAncient(itemType == ItemType::Ancient);
	tempVar5->setArmorItemIndex(armorSetIndex);
	tempVar5->setArmorItemLevel(itemLevel);
	tempVar5->setArmorExcellent(itemType == ItemType::Excellent);
	tempVar5->setArmorAncient(itemType == ItemType::Ancient);
	tempVar5->setPantsItemIndex(armorSetIndex);
	tempVar5->setPantsItemLevel(itemLevel);
	tempVar5->setPantsExcellent(itemType == ItemType::Excellent);
	tempVar5->setPantsAncient(itemType == ItemType::Ancient);
	tempVar5->setGlovesItemIndex(armorSetIndex);
	tempVar5->setGlovesItemLevel(itemLevel);
	tempVar5->setGlovesExcellent(itemType == ItemType::Excellent);
	tempVar5->setGlovesAncient(itemType == ItemType::Ancient);
	tempVar5->setBootsItemIndex(armorSetIndex);
	tempVar5->setBootsItemLevel(itemLevel);
	tempVar5->setBootsExcellent(itemType == ItemType::Excellent);
	tempVar5->setBootsAncient(itemType == ItemType::Ancient);
	tempVar5->setLeftHandItemIndex(static_cast<unsigned char>(leftHandItemIndex));
	tempVar5->setLeftHandItemGroup(static_cast<unsigned char>(leftHandItemGroupIndex));
	tempVar5->setLeftHandItemLevel(static_cast<unsigned char>(itemLevel));
	tempVar5->setLeftHandExcellent(itemType == ItemType::Excellent);
	tempVar5->setLeftHandAncient(itemType == ItemType::Ancient);
	tempVar5->setRightHandItemIndex(static_cast<unsigned char>(rightHandItemIndex));
	tempVar5->setRightHandItemGroup(static_cast<unsigned char>(rightHandItemGroupIndex));
	tempVar5->setRightHandItemLevel(static_cast<unsigned char>(itemLevel));
	tempVar5->setRightHandExcellent(itemType == ItemType::Excellent);
	tempVar5->setRightHandAncient(itemType == ItemType::Ancient);
	tempVar5->setWingInfo(WingAppearance(static_cast<unsigned char>(itemLevel), 0, wingIndex));
	tempVar5->setRidingVehicle(vehicleIndex);

	delete tempVar5;
	return (((_selectCharacterClassOptionControl->getValue().value()->first) != nullptr) ? _selectCharacterClassOptionControl->getValue().value()->first : L"", static_cast<PlayerClass>(_selectCharacterClassOptionControl->getValue().value()->second), 1, tempVar5);
}
