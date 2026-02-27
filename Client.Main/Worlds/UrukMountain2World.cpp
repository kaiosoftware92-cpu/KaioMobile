#include "UrukMountain2World.h"
#include "../MuGame.h"
#include "../Core/Client/ClientEnums.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

	UrukMountain2World::UrukMountain2World() : WalkableWorldControl(95)
	{

	}

	void UrukMountain2World::AfterLoad()
	{
		Vector2 *defaultSpawn = new Vector2(125, 193);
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

//C# TO C++ CONVERTER TODO TASK: A 'delete defaultSpawn' statement was not added since defaultSpawn was assigned to another object. Handle memory management manually.
	}
}
