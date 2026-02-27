#include "DeviasWorld.h"
#include "../MuGame.h"
#include "../Core/Client/ClientEnums.h"

using namespace Client::Main::Configuration;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Worlds::Devias;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

	DeviasWorld::DeviasWorld() : WalkableWorldControl(3)
	{
		setBackgroundMusicPath(L"Music/Devias.mp3");
		setAmbientSoundPath(L"Sound/aWind.wav"); // Wind ambient for open spaces
		setName(L"Devias");
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *DeviasWorld::Load()
	{
		auto snowSettings = MuGame::getAppSettings() == nullptr ? nullptr : (MuGame::getAppSettings()->getEnvironment() == nullptr ? nullptr : MuGame::getAppSettings()->getEnvironment()->getDeviasSnow());
		if (snowSettings == nullptr ? nullptr : snowSettings.Enabled != false)
		{
			DeviasSnowEffectSettings tempVar();
			_snowEffect = new DeviasSnowAmbientEffect(this, (snowSettings != nullptr) ? snowSettings : &tempVar);
			getObjects()->Add(_snowEffect);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await WalkableWorldControl::Load();
	}

	void DeviasWorld::AfterLoad()
	{
		Vector2 *defaultSpawn = new Vector2(219, 24);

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

		getTerrain()->ConfigureGrass(1.0f, std::vector<unsigned char> {1});

		WalkableWorldControl::AfterLoad();

//C# TO C++ CONVERTER TODO TASK: A 'delete defaultSpawn' statement was not added since defaultSpawn was assigned to another object. Handle memory management manually.
	}

	void DeviasWorld::CreateMapTileObjects()
	{
		WalkableWorldControl::CreateMapTileObjects();

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[0] = typeof(TreeObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[75] = typeof(TreeObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[19] = typeof(AuroraObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[20] = typeof(SteelDoorObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[65] = typeof(SteelDoorObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[67] = typeof(SteelDoorObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[86] = typeof(SteelDoorObject); // Sliding doors

		for (auto i = 76; i < 79; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[i] = typeof(HouseWallObject); // Wall
		}

		for (auto i = 81; i < 83; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[i] = typeof(HouseWallObject); // Roof
		}

		for (auto i = 83; i < 86; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[i] = typeof(FlagObject);
		}

		for (auto i = 88; i < 89; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[i] = typeof(SteelDoorObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[91] = typeof(RestPlaceObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[98] = typeof(HouseWallObject); // Roof
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[99] = typeof(HouseWallObject); // Roof
	}

	DeviasWorld::~DeviasWorld()
	{
		if (_snowEffect != nullptr)
		{
			getObjects()->Remove(_snowEffect);
			delete _snowEffect;
			_snowEffect = nullptr;
		}

//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}
}
