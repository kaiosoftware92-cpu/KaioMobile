//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "SteelDoorObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;

namespace Client::Main::Objects::Worlds::Devias
{

	int SteelDoorObject::getRotationDirection() const
	{
		return RotationDirection;
	}

	void SteelDoorObject::setRotationDirection(int value)
	{
		RotationDirection = value;
	}

	Vector3 *SteelDoorObject::getSlidingDirection() const
	{
		return SlidingDirection;
	}

	void SteelDoorObject::setSlidingDirection(Vector3 *value)
	{
		SlidingDirection = value;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *SteelDoorObject::Load()
	{
		setBlendState(getBlendState()->AlphaBlend);
		setLightEnabled(true);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object3/Object{0}.bmd", getType() + 1)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		// Determine if these are sliding doors (e.g., type 86)
		_isSlidingDoor = (getType() == 86);
		if (_isSlidingDoor)
		{
			// Assume that doors are closed during loading
			_closedPosition = getPosition();
		}

		_isFullyLoaded = true;
		FindPairedDoor();
	}

	void SteelDoorObject::FindPairedDoor()
	{
		WalkableWorldControl *walkableWorld = dynamic_cast<WalkableWorldControl*>(getWorld());
		if (_pairedDoor != nullptr || !(walkableWorld != nullptr))
		{
			return;
		}

		// For rotating doors – if a mapping exists, use it; otherwise, pair doors of the same type.
		int targetType = getType();
		if (!_isSlidingDoor)
		{
			int mappedType;
			if (DoorPairs::TryGetValue(getType(), mappedType))
			{
				targetType = mappedType;
			}
		}
		// For sliding doors (type 86), pair doors of the same type.

		// Find another door that meets the criteria:
		// - a different object than this,
		// - of type targetType,
		// - not yet paired,
		// - fully loaded (prevents using uninitialized _closedPosition),
		// - located within a certain radius.
		auto nearbyDoor = walkableWorld->getObjects()->OfType<SteelDoorObject*>().FirstOrDefault([&] (std::any door)
		{
			Vector2 tempVar(getPosition()->X, getPosition()->Y);
			Vector2 tempVar2(door::Position::X, door::Position::Y);
			return door != this && door->Type == targetType && door->_pairedDoor == nullptr && door::_isFullyLoaded && Vector2::Distance(&tempVar, &tempVar2) < 500.0f;
		}); // Distance threshold – adjust as needed

		if (nearbyDoor != nullptr)
		{
			_pairedDoor = nearbyDoor;
			nearbyDoor->_pairedDoor = this;

			if (_isSlidingDoor)
			{
				// --- Pairing for sliding doors (type 86) ---
				// Calculate the vector connecting the doors, ignoring the Z axis (movement occurs on the XY plane)
				Vector3 *diff = nearbyDoor->Position - this->getPosition();
				Vector3 *diffXY = new Vector3(diff->X, diff->Y, 0);
				if (diffXY != Vector3::Zero)
				{
					Vector3 *normDiff = Vector3::Normalize(diffXY);
					// We determine that these doors slide in opposite directions:
					// - this door: in the opposite direction to the connecting vector,
					// - partner door: along the vector.
					this->setSlidingDirection(-normDiff);
					nearbyDoor->SlidingDirection = normDiff;
				}
				else
				{
					// When the doors are exactly in the same position – set default directions
					Vector3 tempVar3(1, 0, 0);
					this->setSlidingDirection(&tempVar3);
					nearbyDoor->SlidingDirection = new Vector3(-1, 0, 0);
				}

				// Calculate the open position: closed position shifted by SLIDING_DISTANCE along the sliding direction.
				_openPosition = _closedPosition + getSlidingDirection() * SLIDING_DISTANCE;
				nearbyDoor->_openPosition = nearbyDoor->_closedPosition + nearbyDoor->SlidingDirection * SLIDING_DISTANCE;

//C# TO C++ CONVERTER TODO TASK: A 'delete diffXY' statement was not added since diffXY was passed to a method or constructor. Handle memory management manually.
			}
			else
			{
				// --- Pairing for rotating doors ---
				constexpr float epsilon = 0.1f;
				float normalizedAngle = getAngle()->Z % MathHelper::TwoPi;
				if (std::abs(normalizedAngle) < epsilon || std::abs(normalizedAngle - MathHelper::TwoPi) < epsilon)
				{
					setRotationDirection(-1);
					nearbyDoor->RotationDirection = 1;
				}
				else if (std::abs(normalizedAngle - MathHelper::Pi) < epsilon)
				{
					setRotationDirection(1);
					nearbyDoor->RotationDirection = -1;
				}
				else
				{
					if (getPosition()->X < nearbyDoor->Position.X)
					{
						setRotationDirection(-1);
						nearbyDoor->RotationDirection = 1;
					}
					else
					{
						setRotationDirection(1);
						nearbyDoor->RotationDirection = -1;
					}
				}
			}
		}
	}

	void SteelDoorObject::StartRotation(bool open)
	{
		_isRotating = true;
		_rotationTimer = 0.0f;
		_startAngle = getAngle()->Z;
		float rotationAmount = MathHelper::PiOver2 * getRotationDirection();
		_targetAngle = open ? _startAngle + rotationAmount : _startAngle - rotationAmount;

		if (_pairedDoor != nullptr)
		{
			_pairedDoor->StartRotationInternal(open);
		}

		if (getType() == 86)
		{
			SoundController::getInstance()->PlayBuffer(L"Sound/aCastleDoor.wav");
		}
		else
		{
			SoundController::getInstance()->PlayBuffer(L"Sound/aDoor.wav");
		}
	}

	void SteelDoorObject::StartRotationInternal(bool open)
	{
		if (_isRotating)
		{
			return;
		}

		_isRotating = true;
		_rotationTimer = 0.0f;
		_startAngle = getAngle()->Z;
		float rotationAmount = MathHelper::PiOver2 * getRotationDirection();
		_targetAngle = open ? _startAngle + rotationAmount : _startAngle - rotationAmount;
	}

	void SteelDoorObject::UpdateRotation(GameTime *gameTime)
	{
		if (_isRotating)
		{
			_rotationTimer += static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
			float progress = std::min(_rotationTimer / ROTATION_DURATION, 1.0f);
			float smoothProgress = static_cast<float>(1 - std::cos(progress * M_PI)) / 2.0f;
			float currentAngle = MathHelper::Lerp(_startAngle, _targetAngle, smoothProgress);

			Vector3 tempVar(getAngle()->X, getAngle()->Y, currentAngle);
			setAngle(&tempVar);

			if (progress >= 1.0f)
			{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
