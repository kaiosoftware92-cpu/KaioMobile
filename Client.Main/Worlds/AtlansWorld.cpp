#include "AtlansWorld.h"
#include "../MuGame.h"
#include "../Core/Client/ClientEnums.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Worlds::Atlans;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

	AtlansWorld::AtlansWorld() : WalkableWorldControl(8)
	{
		setBackgroundMusicPath(L"Music/atlans.mp3");
		setName(L"Atlans");
	}

	void AtlansWorld::AfterLoad()
	{
		Vector2 *defaultSpawn = new Vector2(20, 20);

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

		// Initialize fish boid system for underwater areas
		_boidManager = new BoidManager(this);

		WalkableWorldControl::AfterLoad();

//C# TO C++ CONVERTER TODO TASK: A 'delete defaultSpawn' statement was not added since defaultSpawn was assigned to another object. Handle memory management manually.
	}

	void AtlansWorld::CreateMapTileObjects()
	{
		WalkableWorldControl::CreateMapTileObjects();

		auto waterPlantIndices = std::vector<int> {5, 6, 24, 25, 26, 27, 31, 33};
		for (auto index : waterPlantIndices)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[index] = typeof(WaterPlantObject);
		}

		auto gateIndices = std::vector<int> {32, 34};
		for (auto index : gateIndices)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[index] = typeof(GateObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[22] = typeof(BubblesObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[23] = typeof(WaterPortalObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[38] = typeof(LightBeamObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[39] = typeof(RestPlaceObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[40] = typeof(PortalObject);
	}

	void AtlansWorld::Update(GameTime *time)
	{
		WalkableWorldControl::Update(time);

		// Update fish boid system
		_boidManager == nullptr ? nullptr : _boidManager->Update(time);
	}

	AtlansWorld::~AtlansWorld()
	{
		delete _boidManager;
		// Clean up fish before disposing world
		_boidManager == nullptr ? nullptr : _boidManager->Clear();
		_boidManager = nullptr;

//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}
}
