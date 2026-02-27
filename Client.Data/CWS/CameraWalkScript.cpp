#include "CameraWalkScript.h"
#include "WayPoint.h"

namespace Client::Data::CWS
{

	std::vector<WayPoint> CameraWalkScript::getWayPoints() const
	{
		return WayPoints;
	}

	void CameraWalkScript::setWayPoints(const std::vector<WayPoint> &value)
	{
		WayPoints = value;
	}
}
