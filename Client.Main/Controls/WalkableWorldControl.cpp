//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "WalkableWorldControl.h"
#include "../MuGame.h"
#include "../Scenes/BaseScene.h"
#include "../Constants.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Monsters;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls
{

	WalkerObject *WalkableWorldControl::getWalker() const
	{
		return Walker;
	}

	void WalkableWorldControl::setWalker(WalkerObject *value)
	{
		Walker = value;
	}

	unsigned char WalkableWorldControl::getMouseTileX() const
	{
		return MouseTileX;
	}

	void WalkableWorldControl::setMouseTileX(unsigned char value)
	{
		MouseTileX = value;
	}

	unsigned char WalkableWorldControl::getMouseTileY() const
	{
		return MouseTileY;
	}

	void WalkableWorldControl::setMouseTileY(unsigned char value)
	{
		MouseTileY = value;
	}

	float WalkableWorldControl::getExtraHeight() const
	{
		return ExtraHeight;
	}

	void WalkableWorldControl::setExtraHeight(float value)
	{
		ExtraHeight = value;
	}

	int WalkableWorldControl::getHeroTile() const
	{
		return HeroTile;
	}

	void WalkableWorldControl::setHeroTile(int value)
	{
		HeroTile = value;
	}

	WalkableWorldControl::WalkableWorldControl(short worldIndex) : WorldControl(worldIndex)
	{
		setInteractive(true);
	}

	WalkableWorldControl::WalkableWorldControl(short worldIndex, WalkerObject *walker) : WalkableWorldControl(worldIndex)
	{
		setWalker(walker);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *WalkableWorldControl::Load()
	{
		CursorObject tempVar();
		getObjects()->Add(_cursor = &tempVar);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await WorldControl::Load();
	}

	void WalkableWorldControl::Update(GameTime *time)
	{
		if (getStatus() != GameControlStatus::Ready || !getVisible())
		{
			return;
		}

		setHeroTile(getWorld()->getTerrain()->GetHeroTile(getWalker()->getPosition()->X, getWalker()->getPosition()->Y));

		// some UI overlay has the mouse, skip click-to-move this frame.
		if (getScene() != nullptr && getScene()->getMouseHoverControl() != nullptr && getScene()->getMouseHoverControl() != getScene()->World)
		{
			// a UI element has focus or mouse over, and it's not the world itself,
			// then the game world shouldn't process its specific click or scroll.
			// The IsMouseInputConsumedThisFrame flag further reinforces this for other inputs.
			WorldControl::Update(time);
			return;
		}

		CalculateMouseTilePos();

		MonsterObject *hoveredMonster = dynamic_cast<MonsterObject*>(getScene()->getMouseHoverObject());

		// Handle click‐to‐move with a simple cooldown
		if (!getScene()->getIsMouseInputConsumedThisFrame() && (getScene()->getMouseControl() == this || getScene()->getMouseControl() == getWorld()) && MuGame::getInstance()->getMouse()->LeftButton == ButtonState::Pressed && _cursorNextMoveTime <= 0.0f)
		{
			// If an NPC is under the cursor, consume click and don't trigger move
			if (dynamic_cast<NPCObject*>(getScene()->getMouseHoverObject()) != nullptr)
			{
				Client::Main::Scenes::BaseScene *bs = dynamic_cast<Client::Main::Scenes::BaseScene*>(getScene());
				if (bs != nullptr)
				{
					bs->SetMouseInputConsumed();
				}
				_cursorNextMoveTime = 250.0f;
				return;
			}
			PlayerObject *player = dynamic_cast<PlayerObject*>(getWalker());
			if (player != nullptr)
			{
				MonsterObject *monster = (hoveredMonster != nullptr) ? hoveredMonster : FindMonsterAtTile(getMouseTileX(), getMouseTileY());
				if (monster != nullptr)
				{
					float attackRange = player->GetAttackRangeTiles();
					if (Vector2::Distance(player->getLocation(), monster->getLocation()) <= attackRange)
					{
						player->Attack(monster);
						Client::Main::Scenes::BaseScene *bs = dynamic_cast<Client::Main::Scenes::BaseScene*>(getScene());
						if (bs != nullptr)
						{
							bs->SetMouseInputConsumed();
						}
						_cursorNextMoveTime = 250.0f;
						return;
					}
				}
			}

			_cursorNextMoveTime = 250.0f;
			auto newTile = new Vector2(getMouseTileX(), getMouseTileY());

			if (!IsWalkable(newTile))
			{
//C# TO C++ CONVERTER TODO TASK: A 'delete newTile' statement was not added since newTile was passed to a method or constructor. Handle memory management manually.
				return;
			}

			// Don't allow movement if player is dead
			if (!getWalker()->IsAlive())
			{
//C# TO C++ CONVERTER TODO TASK: A 'delete newTile' statement was not added since newTile was passed to a method or constructor. Handle memory management manually.
				return;
			}

			float worldX = newTile->X * Constants::TERRAIN_SCALE;
			float worldY = newTile->Y * Constants::TERRAIN_SCALE;
			float height = getTerrain()->RequestTerrainHeight(worldX, worldY) + getExtraHeight();
			Vector3 tempVar(50.0f, 40.0f, 0);
			_cursor->setPosition(new Vector3(worldX, worldY, height) + &tempVar);
			getWalker()->MoveTo(newTile);

//C# TO C++ CONVERTER TODO TASK: A 'delete newTile' statement was not added since newTile was passed to a method or constructor. Handle memory management manually.
		}
		else if (_cursorNextMoveTime > 0.0f)
		{
			_cursorNextMoveTime -= static_cast<float>(time->ElapsedGameTime.TotalMilliseconds);
		}

		auto mouseState = MuGame::getInstance()->getMouse();
		int currentScroll = mouseState->ScrollWheelValue;
		int scrollDiff = currentScroll - _previousScrollValue;
		if (scrollDiff != 0 && !getScene()->getIsMouseInputConsumedThisFrame()) // check if UI already handled scroll
		{
			float zoomChange = scrollDiff / 100.0f * 100.0f;
			_targetCameraDistance = MathHelper::Clamp(_targetCameraDistance - zoomChange, 100.0f, 500.0f); // Assuming 500f as the maximum camera distance
		}
		_previousScrollValue = currentScroll;

		WorldControl::Update(time);
	}

	void WalkableWorldControl::CalculateMouseTilePos()
	{
		// Use mouse position in back buffer space (handles fullscreen borderless scaling)
		auto currentMousePos = MuGame::getInstance()->getMouseInBackBuffer();
		auto currentCamPos = Camera::getInstance()->getPosition();
		bool isButtonHeld = MuGame::getInstance()->getMouse()->LeftButton == ButtonState::Pressed;

		// Use cache only when mouse button is NOT held and position hasn't changed
		// When button is held, always recalculate to support continuous movement
		if (!isButtonHeld && currentMousePos == _lastMouseInBackBuffer && currentCamPos == _lastCameraPosition)
		{
			return; // Use cached MouseTileX/MouseTileY values
		}

		_lastMouseInBackBuffer = currentMousePos;
		_lastCameraPosition = currentCamPos;

		// Create viewport from actual back buffer size (not GraphicsDevice.Viewport which may be stale
		// from render target usage during previous Draw() call)
		auto gd = GraphicsManager::getInstance()->getGraphicsDevice();
		auto viewport = new Viewport(0, 0, gd->PresentationParameters.BackBufferWidth, gd->PresentationParameters.BackBufferHeight);

		auto cam = Camera::getInstance();
		auto proj = cam->getProjection();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
