//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "LorenciaWorld.h"
#include "../MuGame.h"
#include "../Core/Client/ClientEnums.h"

using namespace Client::Main::Configuration;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Monsters;
using namespace Client::Main::Objects::Worlds::Lorencia;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

	LorenciaWorld::LorenciaWorld() : WalkableWorldControl(1)
	{
		setBackgroundMusicPath(L"Music/MuTheme.mp3");
		setAmbientSoundPath(L"Sound/aWind.wav"); // Wind ambient for open spaces
		setName(L"Lorencia");
	}

	void LorenciaWorld::AfterLoad()
	{
		Vector2 *defaultSpawn = new Vector2(138, 124);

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

		getTerrain()->setWaterSpeed(0.05f);
		getTerrain()->setDistortionAmplitude(0.2f);
		getTerrain()->setDistortionFrequency(1.0f);

		// Configure grass settings for Lorencia - normal brightness
		getTerrain()->ConfigureGrass(2.0f, std::vector<unsigned char> {0});

		SoundController::getInstance()->PreloadBackgroundMusic(pubMusicPath);

		// Initialize bird system for outdoor areas
		_birdManager = new BirdManager(this);

		WalkableWorldControl::AfterLoad();

//C# TO C++ CONVERTER TODO TASK: A 'delete defaultSpawn' statement was not added since defaultSpawn was assigned to another object. Handle memory management manually.
	}

	void LorenciaWorld::CreateMapTileObjects()
	{
		WalkableWorldControl::CreateMapTileObjects();

		for (auto i = 0; i < 13; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[i] = typeof(TreeObject);
		}

		for (auto i = 0; i < 8; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[20 + i] = typeof(GrassObject);
		}

		for (auto i = 0; i < 5; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[30 + i] = typeof(StoneObject);
		}

		for (auto i = 0; i < 3; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[40 + i] = typeof(StoneStatueObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[43] = typeof(SteelStatueObject);

		for (auto i = 0; i < 3; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[44 + i] = typeof(TombObject);
		}

		for (auto i = 0; i < 2; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[50 + i] = typeof(FireLightObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[52] = typeof(BonfireObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[55] = typeof(DungeonGateObject);

		for (auto i = 0; i < 2; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[56 + i] = typeof(MerchantAnimalObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[58] = typeof(TreasureDrumObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[59] = typeof(TreasureChestObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[60] = typeof(ShipObject);

		for (auto i = 0; i < 3; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[65 + i] = typeof(SteelWallObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[68] = typeof(SteelDoorObject);

		for (auto i = 0; i < 6; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[69 + i] = typeof(StoneWallObject);
		}

		for (auto i = 0; i < 4; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[75 + i] = typeof(MuWallObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[80] = typeof(BridgeObject);

		for (auto i = 0; i < 4; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[81 + i] = typeof(FenceObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[85] = typeof(BridgeStoneObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[90] = typeof(StreetLightObject);

		for (auto i = 0; i < 3; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[91 + i] = typeof(CannonObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[95] = typeof(CurtainObject);

		for (auto i = 0; i < 2; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[96 + i] = typeof(SignObject);
		}

		for (auto i = 0; i < 4; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[98 + i] = typeof(CarriageObject);
		}

		for (auto i = 0; i < 2; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[102 + i] = typeof(StrawObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[105] = typeof(WaterSpoutObject);

		for (auto i = 0; i < 4; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[106 + i] = typeof(WellObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[110] = typeof(HangingObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[111] = typeof(StairObject);

		for (auto i = 0; i < 5; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[115 + i] = typeof(HouseObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[120] = typeof(TentObject);

		for (auto i = 0; i < 6; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[121 + i] = typeof(HouseWallObject);
		}

		for (auto i = 0; i < 3; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[127 + i] = typeof(HouseEtcObject);
		}

		for (auto i = 0; i < 3; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[130 + i] = typeof(LightObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[133] = typeof(RestPlaceObject);

		for (auto i = 0; i < 7; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[140 + i] = typeof(FurnitureObject);
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[150] = typeof(CandleObject);

		for (auto i = 0; i < 3; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			getMapTileObjects()[151 + i] = typeof(BeerObject);
		}
	}

	void LorenciaWorld::Update(GameTime *time)
	{
		not_Keyword *WalkableWorldControl = dynamic_cast<not_Keyword*>(getWorld());
		if (WalkableWorldControl != nullptr walkableWorld)
		{
			return;
		}

		WalkableWorldControl::Update(time);

		// Update bird system
		_birdManager == nullptr ? nullptr : _birdManager->Update(time);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
