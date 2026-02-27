#pragma once

namespace Client::Data::CAP
{
	class CameraAnglePosition
	{
	private:
		Vector3 CameraAngle;
		Vector3 HeroPosition;
		Vector3 CameraPosition;
		float CameraDistance = 0;
		float CameraZDistance = 0;
		float CameraRatio = 0;
		float CameraFOV = 0;

	public:
		Vector3 getCameraAngle() const;
		void setCameraAngle(Vector3 value);
		Vector3 getHeroPosition() const;
		void setHeroPosition(Vector3 value);
		Vector3 getCameraPosition() const;
		void setCameraPosition(Vector3 value);
		float getCameraDistance() const;
		void setCameraDistance(float value);
		float getCameraZDistance() const;
		void setCameraZDistance(float value);
		float getCameraRatio() const;
		void setCameraRatio(float value);
		float getCameraFOV() const;
		void setCameraFOV(float value);
	};
}
