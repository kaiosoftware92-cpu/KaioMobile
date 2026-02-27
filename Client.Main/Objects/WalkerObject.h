#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "Client.Main.Objects.ModelObject.h"
#include "../Constants.h"
#include <vector>
#include <deque>
#include <cmath>
#include <optional>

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
	class WalkerObject : public ModelObject
	{
	private:
		float ExtraHeight = 0;
		Vector3 *MoveTargetPosition;
		float MoveSpeed = Constants::MOVE_SPEED;
		unsigned short NetworkId = 0;

	public:
		virtual ~WalkerObject()
		{
			delete _targetAngle;
			delete _location;
			delete _animationController;
		}

	protected:
		bool getRequiresPerFrameAnimation() const override;

		// Fields: rotation and movement
	private:
		Vector3 *_targetAngle;
		Direction _direction = static_cast<Direction>(0);
		Vector2 *_location;
	protected:
		std::deque<Vector2*> _currentPath; // FIFO – cheaper removal than List.RemoveAt(0)
	private:
		unsigned int _moveRequestVersion = 0;

		// Camera control
		float _currentCameraDistance = Constants::DEFAULT_CAMERA_DISTANCE;
		float _targetCameraDistance = Constants::DEFAULT_CAMERA_DISTANCE;
		static constexpr float _minCameraDistance = Constants::MIN_CAMERA_DISTANCE;
		static constexpr float _maxCameraDistance = Constants::MAX_CAMERA_DISTANCE;
		static constexpr float _zoomSpeed = Constants::ZOOM_SPEED;
		int _previousScrollValue = 0;
		bool _mouseScroolToZoom = true;
	public:
		bool getMouseScroolToZoom() const;
		void setMouseScroolToZoom(bool value);

		// Camera rotation
	private:
		float _cameraYaw = Constants::CAMERA_YAW;
		float _cameraPitch = Constants::CAMERA_PITCH;
		static constexpr float _rotationSensitivity = Constants::ROTATION_SENSITIVITY;
		bool _isRotating = false;
		bool _wasRotating = false;

		// Default camera angles
		static constexpr float _defaultCameraDistance = Constants::DEFAULT_CAMERA_DISTANCE;
		static const float _defaultCameraPitch;
		static const float _defaultCameraYaw;

		// Rotation limits
		static const float _maxPitch;
		static const float _minPitch;

		static constexpr float RotationSpeed = 10.0f;
		int _previousActionForSound = -1;
		bool _serverControlledAnimation = false;

		// Properties
	public:
		bool getIsMainWalker() const;

		Vector2 *getLocation() const;
		void setLocation(Vector2 *value);

		float getExtraHeight() const;
		void setExtraHeight(float value);

		Direction getDirection() const;
		void setDirection(Direction value);

		Vector3 *getTargetPosition() const;

		Vector3 *getMoveTargetPosition() const;
		void setMoveTargetPosition(Vector3 *value);
		float getMoveSpeed() const;
		void setMoveSpeed(float value);
		bool getIsMoving() const;
		unsigned short getNetworkId() const;
		void setNetworkId(unsigned short value);

		unsigned short idanim = 0;

		// Public Methods
	protected:
		AnimationController *const _animationController;

	public:
		bool getIsOneShotPlaying() const;

		bool IsAttackOrSkillAnimationPlaying();

		void NotifyOneShotAnimationCompleted();

	protected:
		WalkerObject();

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public new virtual async Task Load()
		virtual Task *Load();

		void Reset();

		/// <summary>
		/// Immediately stops any ongoing movement for this walker.
		/// Clears the current path and locks the movement target to the
		/// current world position so the object stays exactly where it is.
		/// The logical <see cref="Location"/> is also synchronized without
		/// triggering direction changes.
		/// </summary>
		void StopMovement();

		void OnDirectionChanged();

		void Update(GameTime *gameTime) override;

		/// <summary>
		/// Plays the specified action using the centralized animation controller.
		/// </summary>
		void PlayAction(unsigned short actionIndex, bool fromServer = false);

		// Overload for backward compatibility
		void PlayAction(unsigned short actionIndex);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
