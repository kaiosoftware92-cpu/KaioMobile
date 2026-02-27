#include "S6EventWorldBase.h"
#include "../MuGame.h"
#include "../Core/Client/ClientEnums.h"

using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

	S6EventWorldBase::S6EventWorldBase(short worldIndex, const std::wstring &name) : WalkableWorldControl(worldIndex)
	{
		setName(name);
	}

	Vector2 *S6EventWorldBase::getDefaultSpawn() const
	{
		return new Vector2(128, 128);
	}

	void S6EventWorldBase::AfterLoad()
	{
		Vector2 *defaultSpawn = getDefaultSpawn();

		getWalker()->Reset();

		bool shouldUseDefaultSpawn = false;
		if (MuGame::getNetwork() == nullptr || MuGame::getNetwork()->getCurrentState() == Core::Client::ClientConnectionState::Initial || MuGame::getNetwork()->getCurrentState() == Core::Client::ClientConnectionState::Disconnected)
		{
			shouldUseDefaultSpawn = true;
		}
		else if (getWalker()->getLocation() == Vector2::Zero)
		{
			shouldUseDefaultSpawn = true;
		}

		if (shouldUseDefaultSpawn)
		{
			getWalker()->setLocation(defaultSpawn);
		}

		getWalker()->setMoveTargetPosition(getWalker()->getTargetPosition());
		getWalker()->setPosition(getWalker()->getTargetPosition());

		WalkableWorldControl::AfterLoad();
	}
}
