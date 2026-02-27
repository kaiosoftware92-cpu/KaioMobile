//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "WalkerObject.h"
#include "../MuGame.h"
#include "MonsterObject.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Monsters;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Objects
{

	bool WalkerObject::getRequiresPerFrameAnimation() const
	{
		return true;
	}

	bool WalkerObject::getMouseScroolToZoom() const
	{
		return _mouseScroolToZoom;
	}

	void WalkerObject::setMouseScroolToZoom(bool value)
	{
		_mouseScroolToZoom = value;
	}

const float WalkerObject::_defaultCameraPitch = Constants::DEFAULT_CAMERA_PITCH;
const float WalkerObject::_defaultCameraYaw = Constants::DEFAULT_CAMERA_YAW;
const float WalkerObject::_maxPitch = Constants::MAX_PITCH;
const float WalkerObject::_minPitch = Constants::MIN_PITCH;

	bool WalkerObject::getIsMainWalker() const
	{
		WalkableWorldControl *walkableWorld = dynamic_cast<WalkableWorldControl*>(getWorld());
		return walkableWorld != nullptr && walkableWorld->getWalker() == this;
	}

	Vector2 *WalkerObject::getLocation() const
	{
		return _location;
	}

	void WalkerObject::setLocation(Vector2 *value)
	{
		OnLocationChanged(_location, value);
	}

	float WalkerObject::getExtraHeight() const
	{
		return ExtraHeight;
	}

	void WalkerObject::setExtraHeight(float value)
	{
		ExtraHeight = value;
	}

	Direction WalkerObject::getDirection() const
	{
		return _direction;
	}

	void WalkerObject::setDirection(Direction value)
	{
		if (_direction != value)
		{
			_direction = value;
			OnDirectionChanged();
		}
	}

	Vector3 *WalkerObject::getTargetPosition() const
	{
		auto x = getLocation()->X * Constants::TERRAIN_SCALE + 0.5f * Constants::TERRAIN_SCALE;
		auto y = getLocation()->Y * Constants::TERRAIN_SCALE + 0.5f * Constants::TERRAIN_SCALE;
		auto z = World is nullptr ? 0 : getWorld()->getTerrain()->RequestTerrainHeight(x, y);
		return new Vector3(x, y, z);
	}

	Vector3 *WalkerObject::getMoveTargetPosition() const
	{
		return MoveTargetPosition;
	}

	void WalkerObject::setMoveTargetPosition(Vector3 *value)
	{
		MoveTargetPosition = value;
	}

	float WalkerObject::getMoveSpeed() const
	{
		return MoveSpeed;
	}

	void WalkerObject::setMoveSpeed(float value)
	{
		MoveSpeed = value;
	}

	bool WalkerObject::getIsMoving() const
	{
		return Vector3::Distance(getMoveTargetPosition(), getTargetPosition()) > 0.0f;
	}

	unsigned short WalkerObject::getNetworkId() const
	{
		return NetworkId;
	}

	void WalkerObject::setNetworkId(unsigned short value)
	{
		NetworkId = value;
	}

	bool WalkerObject::getIsOneShotPlaying() const
	{
		bool tempVar = _animationController.getIsOneShotPlaying();
		return _animationController == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : false;
	}

	bool WalkerObject::IsAttackOrSkillAnimationPlaying()
	{
		if (!getIsOneShotPlaying())
		{
			return false;
		}

		auto type = _animationController->GetAnimationType(static_cast<unsigned short>(getCurrentAction()));
		return type == AnimationType::Attack || type == AnimationType::Skill;
	}

	void WalkerObject::NotifyOneShotAnimationCompleted()
	{
		_animationController->NotifyAnimationCompleted();
	}

	WalkerObject::WalkerObject() : _animationController(new AnimationController(this))
	{
		setUseSunLight(false); // Characters (players/NPCs/monsters) rely on dynamic lights only, no sun-tint
		setRenderShadow(true); // All walkers (players, NPCs, monsters) should cast shadows
		BoundingBox tempVar(new Vector3(-40, -40, 0), new Vector3(40, 40, 180));
		setBoundingBoxLocal(&tempVar);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public new virtual async Task Load()
	Task *WalkerObject::Load()
	{
		setMoveTargetPosition(Vector3::Zero);
		_previousScrollValue = MuGame::getInstance()->getMouse()->ScrollWheelValue;
		_cameraYaw = _defaultCameraYaw;
		_cameraPitch = _defaultCameraPitch;

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void WalkerObject::Reset()
	{
		_currentPath = std::deque<Vector2*>();
		setMoveTargetPosition(Vector3::Zero);
		_movementIntent = false;

		// Reset animation state to clear any stuck death animations
		_animationController == nullptr ? nullptr : _animationController->Reset();
	}

	void WalkerObject::StopMovement()
	{
		_currentPath.empty() ? nullptr : _currentPath.clear();
		_currentPath = std::deque<Vector2*>();

		// Freeze the object at its current rendered position
		setMoveTargetPosition(getPosition());

		// Update the logical tile position without invoking OnLocationChanged
		_location = new Vector2(static_cast<int>(getPosition()->X / Constants::TERRAIN_SCALE), static_cast<int>(getPosition()->Y / Constants::TERRAIN_SCALE));

		// Align target angle with current rotation to prevent snapping
		_targetAngle = getAngle();
	}

	void WalkerObject::OnDirectionChanged()
	{
		if (dynamic_cast<WalkableWorldControl*>(getWorld()) != nullptr)
		{
			_targetAngle = _direction::ToAngle();
		}
		else
		{
			setAngle(_direction::ToAngle());
		}
	}

	void WalkerObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
		_animationController == nullptr ? nullptr : _animationController->Update(static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds));

		// --- animation test ---
		// if (IsMainWalker)
		// {
		//     KeyboardState currentKeyboardState = Keyboard.GetState();
		//     if (currentKeyboardState.IsKeyDown(Keys.A) && _previousKeyboardState_WalkerTest.IsKeyUp(Keys.A))
		//     {
		//         idanim += 1;
		//         Debug.WriteLine($"[WALKER_ANIM_TEST] Key 'A' pressed. Changing animation to ID: {idanim}");
		//         PlayAction((ushort)idanim);
		//     }

		//     if (currentKeyboardState.IsKeyDown(Keys.B) && _previousKeyboardState_WalkerTest.IsKeyUp(Keys.B)) 
		//     {
		//         idanim -= 1;
		//         Debug.WriteLine($"[WALKER_ANIM_TEST] Key 'A' pressed. Changing animation to ID: {idanim}");
		//         PlayAction((ushort)idanim);
		//     }
		//     _previousKeyboardState_WalkerTest = currentKeyboardState;
		// }
		// -----------------------------------------


		if (getIsMainWalker())
		{
			HandleMouseInput();
		}

		BeforeUpdatePosition(gameTime);
		UpdatePosition(gameTime);

		// Animation handled centrally to preserve cross-action blending


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
