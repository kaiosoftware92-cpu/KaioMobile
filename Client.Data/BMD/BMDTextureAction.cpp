#include "BMDTextureAction.h"

namespace Client::Data::BMD
{

	int BMDTextureAction::getNumAnimationKeys() const
	{
		return NumAnimationKeys;
	}

	void BMDTextureAction::setNumAnimationKeys(int value)
	{
		NumAnimationKeys = value;
	}

	bool BMDTextureAction::getLockPositions() const
	{
		return LockPositions;
	}

	void BMDTextureAction::setLockPositions(bool value)
	{
		LockPositions = value;
	}

	std::vector<Vector3> BMDTextureAction::getPositions() const
	{
		return Positions;
	}

	void BMDTextureAction::setPositions(const std::vector<Vector3> &value)
	{
		Positions = value;
	}

	float BMDTextureAction::getPlaySpeed() const
	{
		return PlaySpeed;
	}

	void BMDTextureAction::setPlaySpeed(float value)
	{
		PlaySpeed = value;
	}
}
