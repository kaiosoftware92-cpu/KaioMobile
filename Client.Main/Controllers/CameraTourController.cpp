#include "CameraTourController.h"
#include "FPSCounter.h"

using namespace Client::Data::CWS;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controllers
{

	std::vector<WayPoint> CameraTourController::getWayPoints() const
	{
		return WayPoints;
	}

	bool CameraTourController::getLoop() const
	{
		return Loop;
	}

	WorldControl *CameraTourController::getWorld() const
	{
		return World;
	}

	CameraTourController::CameraTourController(std::vector<WayPoint> &wayPoints, bool loop, WorldControl *worldControl)
	{
		World = worldControl;
		WayPoints = wayPoints;
		Loop = loop;

		if (getWayPoints().size() > 0)
		{
			auto firstWaypoint = getWayPoints()[0];
			auto terrainHeight = getWorld()->getTerrain()->RequestTerrainHeight(firstWaypoint.CameraX, firstWaypoint.CameraY);
			Vector3 tempVar(firstWaypoint.CameraX, firstWaypoint.CameraY, firstWaypoint.CameraZ + terrainHeight);
			Camera::getInstance()->setPosition(&tempVar);

			if (getWayPoints().size() > 1)
			{
				auto nextWaypoint = getWayPoints()[1];
				auto nextTerrainHeight = getWorld()->getTerrain()->RequestTerrainHeight(nextWaypoint.CameraX, nextWaypoint.CameraY);
				auto nextPosition = new Vector3(nextWaypoint.CameraX, nextWaypoint.CameraY, nextWaypoint.CameraZ + nextTerrainHeight);
				auto initialDirection = Vector3::Normalize(nextPosition - Camera::getInstance()->getPosition());
				Camera::getInstance()->setTarget(Camera::getInstance()->getPosition() + initialDirection);

//C# TO C++ CONVERTER TODO TASK: A 'delete nextPosition' statement was not added since nextPosition was passed to a method or constructor. Handle memory management manually.
			}
			else
			{
				Camera::getInstance()->setTarget(Camera::getInstance()->getPosition() + Vector3::Forward);
			}

			PrepareNextMove();
		}
	}

	void CameraTourController::PrepareNextMove()
	{
		auto currentWaypoint = getWayPoints()[_currentWaypointIndex];
		auto terrainHeight = getWorld()->getTerrain()->RequestTerrainHeight(currentWaypoint.CameraX, currentWaypoint.CameraY);
		_startPosition = Camera::getInstance()->getPosition();
		_endPosition = new Vector3(currentWaypoint.CameraX, currentWaypoint.CameraY, currentWaypoint.CameraZ + terrainHeight);

		float distance = Vector3::Distance(_startPosition, _endPosition);
		float moveSpeed = currentWaypoint.CameraMoveAccel;

		if (moveSpeed <= 0.0f)
		{
			moveSpeed = 0.1f;
		}

		_moveDuration = distance / moveSpeed;

		if (_moveDuration <= 0.0f)
		{
			_moveDuration = 1.0f;
		}

		int nextIndex = _currentWaypointIndex + 1;
		if (nextIndex < getWayPoints().size())
		{
			auto nextWaypoint = getWayPoints()[nextIndex];
			auto nextTerrainHeight = getWorld()->getTerrain()->RequestTerrainHeight(nextWaypoint.CameraX, nextWaypoint.CameraY);
			auto nextPosition = new Vector3(nextWaypoint.CameraX, nextWaypoint.CameraY, nextWaypoint.CameraZ + nextTerrainHeight);
			_endTarget = nextPosition;

			delete nextPosition;
		}
		else
		{
			_endTarget = _endPosition + (Camera::getInstance()->getTarget() - Camera::getInstance()->getPosition());
		}

		_startTarget = Camera::getInstance()->getTarget();
		_moveProgress = 0.0f;
	}

	void CameraTourController::Update(GameTime *gameTime)
	{
		if (_currentWaypointIndex >= getWayPoints().size())
		{
			return;
		}

		auto currentWaypoint = getWayPoints()[_currentWaypointIndex];

		if (_isWaiting)
		{
			_waitTime += static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

			if (_waitTime >= currentWaypoint.Delay)
			{
				_isWaiting = false;
				_waitTime = 0.0f;
				_currentWaypointIndex++;

				if (_currentWaypointIndex >= getWayPoints().size())
				{
					if (getLoop())
					{
						_currentWaypointIndex = 0;
					}
					return;
				}

				PrepareNextMove();
			}
		}
		else
		{
			_moveProgress += FPSCounter::getInstance()->getFpsAnimationFactor() / _moveDuration;
			_moveProgress = MathHelper::Clamp(_moveProgress, 0.0f, 1.0f);

			Camera::getInstance()->setPosition(Vector3::Lerp(_startPosition, _endPosition, _moveProgress));

			float targetStartProgress = 0.7f;
			if (_moveProgress < targetStartProgress)
			{
				Camera::getInstance()->setTarget(_startTarget);
			}
			else
			{
				float adjustedProgress = (_moveProgress - targetStartProgress) / (1.0f - targetStartProgress);
				adjustedProgress = MathHelper::Clamp(adjustedProgress, 0.0f, 1.0f);
				Camera::getInstance()->setTarget(Vector3::Lerp(_startTarget, _endTarget, adjustedProgress));
			}

			Camera::getInstance()->ForceUpdate();

			if (_moveProgress >= 1.0f)
			{
				if (currentWaypoint.Delay > 0.0f)
				{
					_isWaiting = true;
					_waitTime = 0.0f;
				}
				else
				{
					_currentWaypointIndex++;
					if (_currentWaypointIndex < getWayPoints().size())
					{
						PrepareNextMove();
					}
					else if (getLoop())
					{
						_currentWaypointIndex = 0;
						PrepareNextMove();
					}
				}
			}
		}
	}
}
