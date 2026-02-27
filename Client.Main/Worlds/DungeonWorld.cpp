#include "DungeonWorld.h"
#include "../MuGame.h"
#include "../Core/Client/ClientEnums.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Worlds::Dungeon;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

	DungeonWorld::DungeonWorld() : WalkableWorldControl(2)
	{
		setBackgroundMusicPath(L"Music/Dungeon.mp3");
		setAmbientSoundPath(L"Sound/aDungeon.wav"); // Dungeon atmosphere
		setName(L"Dungeon");
	}

	void DungeonWorld::AfterLoad()
	{
		Vector2 *defaultSpawn = new Vector2(232, 126);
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

	void DungeonWorld::CreateMapTileObjects()
	{
		WalkableWorldControl::CreateMapTileObjects();
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[1] = typeof(SpiderWeb1Object);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[17] = typeof(SpiderWeb17Object);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[52] = typeof(RestPlaceObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[60] = typeof(RestPlaceObject);
	}
}
