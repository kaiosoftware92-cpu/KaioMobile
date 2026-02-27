#pragma once

#include <vector>

using namespace Client::Data::CWS;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controllers
{
	class CameraTourController
	{
	private:
		std::vector<WayPoint> WayPoints;
		bool Loop = false;
		WorldControl *World;

		int _currentWaypointIndex = 0;
		float _waitTime = 0.0f;
		bool _isWaiting = false;

		Vector3 *_startPosition;
		Vector3 *_endPosition;
		Vector3 *_startTarget;
		Vector3 *_endTarget;
		float _moveProgress = 0.0f;
		float _moveDuration = 0;

	public:
		virtual ~CameraTourController()
		{
			delete _startPosition;
			delete _endPosition;
			delete _startTarget;
			delete _endTarget;
		}

		std::vector<WayPoint> getWayPoints() const;
		bool getLoop() const;
		WorldControl *getWorld() const;

		CameraTourController(std::vector<WayPoint> &wayPoints, bool loop, WorldControl *worldControl);

	private:
		void PrepareNextMove();

	public:
		void Update(GameTime *gameTime);
	};
}
