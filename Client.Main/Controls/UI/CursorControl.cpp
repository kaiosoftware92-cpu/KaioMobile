//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "CursorControl.h"
#include "../../Objects/Worlds/Devias/RestPlaceObject.h"
#include "../../Objects/Worlds/Noria/SitPlaceObject.h"
#include "../../Objects/Worlds/Lorencia/FurnitureObject.h"
#include "../../Core/Client/CharacterState.h"

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Graphics;
using namespace Client::Main::Objects::NPCS;
using namespace Client::Main::Objects::Monsters;
using namespace Client::Main::Objects::Player;
using namespace Client::Main;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Xna::Framework::Input::Touch;
using namespace Client::Main::Objects;

CursorControl::CursorControl()
{
	setAutoViewSize(false);
	setBlendState(Blendings::Alpha);
	setTexturePath(L"Interface/Cursor.ozt"); // Default cursor texture
	setTileWidth(32);
	setTileHeight(32);
	setTileX(0);
	setTileY(0);
	CurrentAnimation = DefaultAnimation;
	currentTexturePath = getTexturePath();
	currentAnimationState = DefaultAnimation;
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
	restPlaceTypes = {typeof(Client::Main::Objects::Worlds::Devias::RestPlaceObject), typeof(Client::Main::Objects::Worlds::Noria::RestPlaceObject), typeof(Client::Main::Objects::Worlds::Lorencia::RestPlaceObject), typeof(Client::Main::Objects::Worlds::Dungeon::RestPlaceObject), typeof(Client::Main::Objects::Worlds::Atlans::RestPlaceObject)};
}

bool CursorControl::IsSitPlace(std::any obj)
{
	if (!obj.has_value())
	{
		return false;
	}

	// Check for Noria sit place
	if (obj.type() == typeid(Client::Main::Objects::Worlds::Noria::SitPlaceObject))
	{
		return true;
	}

	// For FurnitureObject, trigger sitting action for type 145 or 146.
	Client::Main::Objects::Worlds::Lorencia::FurnitureObject *furniture = dynamic_cast<Client::Main::Objects::Worlds::Lorencia::FurnitureObject*>(obj);
	if (furniture != nullptr)
	{
		return furniture->getType() == 145 || furniture->getType() == 146;
	}

	return false;
}

void CursorControl::SetCursorState(const std::wstring &texturePath, std::vector<Vector2*> &animation)
{
	if (currentTexturePath != texturePath || currentAnimationState != animation)
	{
		currentTexturePath = texturePath;
		currentAnimationState = animation;
		setTexturePath(texturePath);
		CurrentAnimation = animation;

		// Reset animation only when texture/animation actually changes
		animationIndex = 0;
		animationTimer = 0;
		setTileX(static_cast<int>(CurrentAnimation[animationIndex]->X));
		setTileY(static_cast<int>(CurrentAnimation[animationIndex]->Y));
	}
}

bool CursorControl::IsDuelAttackTarget(std::any hoveredObject)
{
	not_Keyword *PlayerObject = dynamic_cast<not_Keyword*>(hoveredObject);
	if (PlayerObject != nullptr player || player::IsDead)
	{
		return false;
	}

	auto state = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterState();
	if (state == nullptr || !state->getIsDuelActive())
	{
		return false;
	}

	unsigned short enemyId = state->GetDuelPlayerId(Client::Main::Core::Client::CharacterState::DuelPlayerType::Enemy);
	return enemyId != 0 && player->NetworkId == enemyId;
}

void CursorControl::Update(GameTime *gameTime)
{
	if (getScene() == nullptr)
	{
		SpriteControl::Update(gameTime);
		return;
	}

	auto hoveredObject = getScene()->getMouseHoverObject();

	DroppedItemObject *dropItem = dynamic_cast<DroppedItemObject*>(lbl->Tag);
	LabelControl *lbl = dynamic_cast<LabelControl*>(getScene()->getMouseHoverControl());
	if (hoveredObject == nullptr && lbl != nullptr && dropItem != nullptr)
	{
		hoveredObject = dropItem;
	}

	bool sitPlace = IsSitPlace(hoveredObject);

	// Check if in repair mode (NPC shop visible and repair mode active)
	bool isRepairMode = NpcShopControl::getInstance() != nullptr && NpcShopControl::getInstance()->getVisible() && NpcShopControl::getInstance()->getIsRepairMode();

	// Check if in self repair mode (inventory visible and self repair mode active)
	bool isSelfRepairMode = InventoryControl::getInstance() != nullptr && InventoryControl::getInstance()->getVisible() && InventoryControl::getInstance()->getIsSelfRepairMode();

	// If touches are available, we use them - standard input on Android
	if (MuGame::getInstance()->getTouch()->Count > 0)
	{
		auto touch = MuGame::getInstance()->getTouch()[0];

		// Use converted UI touch position instead of raw coordinates
		auto uiTouchPos = MuGame::getInstance()->getUiTouchPosition();
		setX(uiTouchPos->X);
		setY(uiTouchPos->Y);

		// Repair mode cursor has priority when active
		if (isRepairMode || isSelfRepairMode)
		{
			if (touch->State == TouchLocationState::Pressed || touch->State == TouchLocationState::Moved)
			{
				// Hammer hitting animation - could rotate if we had rotation support
				SetCursorState(L"Interface/CursorRepair.ozt", DefaultAnimation);
			}
			else
			{
				SetCursorState(L"Interface/CursorRepair.ozt", DefaultAnimation);
			}
		}
		// If the touch is pressed or moved, simulate a click
		else if (touch->State == TouchLocationState::Pressed || touch->State == TouchLocationState::Moved)
		{
			SetCursorState(L"Interface/CursorPush.ozt", DefaultAnimation);
		}
		else
		{
			MonsterObject *monster = dynamic_cast<MonsterObject*>(hoveredObject);
			if ((monster != nullptr && !monster->getIsDead()) || IsDuelAttackTarget(hoveredObject))
			{
				SetCursorState(L"Interface/CursorAttack.ozt", DefaultAnimation);
			}
			else if (dynamic_cast<DroppedItemObject*>(hoveredObject) != nullptr)
			{
				SetCursorState(L"Interface/CursorGet.ozt", DefaultAnimation);
			}
			else if (dynamic_cast<NPCObject*>(hoveredObject) != nullptr)
			{
				SetCursorState(L"Interface/CursorTalk.ozt", TalkAnimation);
			}
			else if (hoveredObject != nullptr && restPlaceTypes.Contains(hoveredObject->GetType()))
			{
				SetCursorState(L"Interface/CursorLeanAgainst.ozt", DefaultAnimation);
			}
			else if (sitPlace)
			{
				SetCursorState(L"Interface/CursorSitDown.ozt", DefaultAnimation);
			}
			else
			{
				SetCursorState(L"Interface/Cursor.ozt", DefaultAnimation);
			}
		}
	}
	else
	{
		// If there are no touches, handle mouse input (e.g. on PC)
		auto uiMouse = MuGame::getInstance()->getUiMouseState();
		setX(uiMouse->X);
		setY(uiMouse->Y);

		// Repair mode cursor has priority when active
		if (isRepairMode || isSelfRepairMode)
		{
			if (uiMouse->LeftButton == ButtonState::Pressed)
			{
				// Hammer hitting animation - could rotate if we had rotation support
				SetCursorState(L"Interface/CursorRepair.ozt", DefaultAnimation);
			}
			else
			{
				SetCursorState(L"Interface/CursorRepair.ozt", DefaultAnimation);
			}

			// Still handle NPC clicks even in repair mode
			NPCObject *npc = dynamic_cast<NPCObject*>(hoveredObject);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
