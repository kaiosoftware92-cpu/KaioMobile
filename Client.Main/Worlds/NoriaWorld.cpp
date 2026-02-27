#include "NoriaWorld.h"
#include "../MuGame.h"
#include "../Core/Client/ClientEnums.h"

using namespace Client::Main::Configuration;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Monsters;
using namespace Client::Main::Objects::NPCS;
using namespace Client::Main::Objects::Worlds::Noria;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

	NoriaWorld::NoriaWorld() : WalkableWorldControl(4)
	{
		setBackgroundMusicPath(L"Music/Noria.mp3");
		setAmbientSoundPath(L"Sound/aForest.wav"); // Forest atmosphere for Noria
		setName(L"Noria");
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *NoriaWorld::Load()
	{
		auto leafSettings = MuGame::getAppSettings() == nullptr ? nullptr : (MuGame::getAppSettings()->getEnvironment() == nullptr ? nullptr : MuGame::getAppSettings()->getEnvironment()->getNoriaLeaf());
		if (leafSettings == nullptr ? nullptr : leafSettings.Enabled != false)
		{
			NoriaLeafEffectSettings tempVar();
			_leafEffect = new NoriaLeafAmbientEffect(this, (leafSettings != nullptr) ? leafSettings : &tempVar);
			getObjects()->Add(_leafEffect);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await WalkableWorldControl::Load();

		// Objects.Add(new ElfLala() { Location = new Vector2(173, 125), Direction = Models.Direction.SouthWest });
		// Objects.Add(new EoTheCraftsman() { Location = new Vector2(195, 124), Direction = Models.Direction.South });
		// Objects.Add(new Charon() { Location = new Vector2(171, 104), Direction = Models.Direction.SouthEast });
		// Objects.Add(new IceQueen() { Location = new Vector2(175, 117), Direction = Models.Direction.South });
	}

	void NoriaWorld::AfterLoad()
	{
		Vector2 *defaultSpawn = new Vector2(174, 123);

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

		// water animation parameters for Noria
		getTerrain()->setWaterSpeed(0.05f); // Example: faster water movement
		getTerrain()->setDistortionAmplitude(0.1f); // Example: stronger distortion
		getTerrain()->setDistortionFrequency(2.0f); // Example: lower frequency for distortion

		// Configure grass settings for Noria - brighter grass for desert-like environment
		getTerrain()->ConfigureGrass(1.0f, std::vector<unsigned char> {0, 2});

		// Initialize butterfly system for outdoor areas
		_butterflyManager = new ButterflyManager(this);

		WalkableWorldControl::AfterLoad();

//C# TO C++ CONVERTER TODO TASK: A 'delete defaultSpawn' statement was not added since defaultSpawn was assigned to another object. Handle memory management manually.
	}

	void NoriaWorld::CreateMapTileObjects()
	{
		WalkableWorldControl::CreateMapTileObjects();

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[39] = typeof(ChaosMachineObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[38] = typeof(RestPlaceObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[8] = typeof(SitPlaceObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[6] = typeof(ClimberObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[37] = typeof(LightBeamObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[18] = typeof(EoTheCraftsmanPlaceObject);
	}

	void NoriaWorld::Update(GameTime *time)
	{
		WalkableWorldControl::Update(time);

		// Update butterfly system
		_butterflyManager == nullptr ? nullptr : _butterflyManager->Update(time);
	}

	NoriaWorld::~NoriaWorld()
	{
		delete _butterflyManager;
		// Clean up butterflies before disposing world
		_butterflyManager == nullptr ? nullptr : _butterflyManager->Clear();
		_butterflyManager = nullptr;

		if (_leafEffect != nullptr)
		{
			getObjects()->Remove(_leafEffect);
			delete _leafEffect;
			_leafEffect = nullptr;
		}

//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}
}
