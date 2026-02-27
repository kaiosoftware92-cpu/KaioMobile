#pragma once

#include <vector>

namespace Client::Data::BMD
{
	class BMDTextureAction
	{
	private:
		int NumAnimationKeys = 0;
		bool LockPositions = false;
		std::vector<Vector3> Positions = [];
		float PlaySpeed = 1.0f;

	public:
		int getNumAnimationKeys() const;
		void setNumAnimationKeys(int value);
		bool getLockPositions() const;
		void setLockPositions(bool value);
		std::vector<Vector3> getPositions() const;
		void setPositions(const std::vector<Vector3> &value);
		float getPlaySpeed() const;
		void setPlaySpeed(float value);
	};
}
