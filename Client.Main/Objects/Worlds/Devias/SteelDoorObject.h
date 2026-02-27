#pragma once

#define _USE_MATH_DEFINES
#include "../../Client.Main.Objects.ModelObject.h"
#include <unordered_map>
#include <cmath>
#include <limits>
#include "stringhelper.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;

namespace Client::Main::Objects::Worlds::Devias
{
	class SteelDoorObject : public ModelObject
	{
	private:
		int RotationDirection = 1;
		Vector3 *SlidingDirection;

		// --- Common fields ---
		bool _isOpen = false;
		SteelDoorObject *_pairedDoor = nullptr;

		// --- Fields for rotating doors ---
		bool _isRotating = false;
		static constexpr float ROTATION_DURATION = 2.0f;
		float _rotationTimer = 0.0f;
		static constexpr float ROTATION_PROXIMITY = 3.0f;
		float _startAngle = 0.0f;
		float _targetAngle = 0.0f;
	public:
		virtual ~SteelDoorObject()
		{
			delete _pairedDoor;
			delete _closedPosition;
			delete _openPosition;
			delete _startPosition;
			delete _targetPosition;
		}

		int getRotationDirection() const;
		void setRotationDirection(int value);

		// --- Fields for sliding doors (type 86) ---
	private:
		bool _isSlidingDoor = false;
		bool _isSlidingAnimating = false;
		static constexpr float SLIDING_DURATION = 2.0f;
		float _slidingTimer = 0.0f;
		Vector3 *_closedPosition; // Closed position – set during loading
		Vector3 *_openPosition; // Open position – calculated during pairing
		Vector3 *_startPosition; // Starting position for sliding animation
		Vector3 *_targetPosition; // Target position for animation
	public:
		Vector3 *getSlidingDirection() const;
		void setSlidingDirection(Vector3 *value);
	private:
		static constexpr float SLIDING_DISTANCE = 200.0f; // Sliding distance – adjust as needed
		bool _isFullyLoaded = false; // Flag to prevent pairing before load completes

		// --- Dictionary of pairs (for rotating doors, e.g., 88/65) ---
		// For other types (e.g., 20 or 86), pair doors of the same type.
		static readonly std::unordered_map<int, int> DoorPairs = new()
		{
			{
				88, 65
			}
		   ,
		}

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		void FindPairedDoor();

//		#region Rotation Animation (rotating doors)
		void StartRotation(bool open);

		void StartRotationInternal(bool open);

		void UpdateRotation(GameTime *gameTime);
//		#endregion

//		#region Sliding Animation (sliding doors, type 86)
		void StartSliding(bool open);

		void StartSlidingInternal(bool open);

		void UpdateSliding(GameTime *gameTime);
//		#endregion

	public:
		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;
	};
}
