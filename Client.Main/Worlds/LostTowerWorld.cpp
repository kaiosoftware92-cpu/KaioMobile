#include "LostTowerWorld.h"
#include "../MuGame.h"
#include "../Core/Client/ClientEnums.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Worlds::LostTower;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

	LostTowerWorld::LostTowerWorld() : WalkableWorldControl(5)
	{
		setBackgroundMusicPath(L"Music/lost_tower_b.mp3");
		setAmbientSoundPath(L"Sound/aTower.wav"); // Tower atmosphere
		setName(L"Lost Tower");
	}

	void LostTowerWorld::AfterLoad()
	{
		Vector2 *defaultSpawn = new Vector2(208, 81);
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

	void LostTowerWorld::CreateMapTileObjects()
	{
		WalkableWorldControl::CreateMapTileObjects();
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[18] = typeof(LightBeamObject);
	}
}
