#pragma once

#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::CWS { class WayPoint; }

namespace Client::Data::CWS
{
	class CameraWalkScript
	{
	private:
		std::vector<WayPoint> WayPoints = [];

	public:
		std::vector<WayPoint> getWayPoints() const;
		void setWayPoints(const std::vector<WayPoint> &value);
	};
}
