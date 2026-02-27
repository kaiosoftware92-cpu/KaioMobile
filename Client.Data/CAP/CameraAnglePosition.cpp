#include "CameraAnglePosition.h"

namespace Client::Data::CAP
{

	Vector3 CameraAnglePosition::getCameraAngle() const
	{
		return CameraAngle;
	}

	void CameraAnglePosition::setCameraAngle(Vector3 value)
	{
		CameraAngle = value;
	}

	Vector3 CameraAnglePosition::getHeroPosition() const
	{
		return HeroPosition;
	}

	void CameraAnglePosition::setHeroPosition(Vector3 value)
	{
		HeroPosition = value;
	}

	Vector3 CameraAnglePosition::getCameraPosition() const
	{
		return CameraPosition;
	}

	void CameraAnglePosition::setCameraPosition(Vector3 value)
	{
		CameraPosition = value;
	}

	float CameraAnglePosition::getCameraDistance() const
	{
		return CameraDistance;
	}

	void CameraAnglePosition::setCameraDistance(float value)
	{
		CameraDistance = value;
	}

	float CameraAnglePosition::getCameraZDistance() const
	{
		return CameraZDistance;
	}

	void CameraAnglePosition::setCameraZDistance(float value)
	{
		CameraZDistance = value;
	}

	float CameraAnglePosition::getCameraRatio() const
	{
		return CameraRatio;
	}

	void CameraAnglePosition::setCameraRatio(float value)
	{
		CameraRatio = value;
	}

	float CameraAnglePosition::getCameraFOV() const
	{
		return CameraFOV;
	}

	void CameraAnglePosition::setCameraFOV(float value)
	{
		CameraFOV = value;
	}
}
