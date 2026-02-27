#include "IcarusWorld.h"
#include "../MuGame.h"
#include "../Core/Client/ClientEnums.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Worlds::Icarus;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

Color *const IcarusWorld::CLEAR_COLOR = new Color(3.0f / 256.0f, 25.0f / 256.0f, 44.0f / 256.0f, 1.0f);

	IcarusWorld::IcarusWorld() : WalkableWorldControl(11)
	{
		setEnableShadows(false);
		// Intentionally load only specified terrain tile textures for Icarus.
		getTerrain()->setTextureMappingFiles(std::unordered_map<int, std::wstring>
		{
			{10, L"TileRock04.OZJ"}
		});
		setExtraHeight(0.0f);
		setBackgroundMusicPath(L"Music/icarus.mp3");
		setAmbientSoundPath(L"Sound/aHeaven.wav"); // Heaven atmosphere for Icarus
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *IcarusWorld::Load()
	{
		// Objects.Add(_cloudLight = new CloudLightEffect());
		// Objects.Add(_jointThunder = new JointThunderEffect());

		// Create sky-wide cloud system instead of individual objects
		_skyCloudSystem = new SkyCloudSystem();
		getObjects()->Add(_skyCloudSystem);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await WalkableWorldControl::Load();
	}

	void IcarusWorld::AfterLoad()
	{
		Vector2 *defaultSpawn = new Vector2(14, 12);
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

	void IcarusWorld::CreateMapTileObjects()
	{
		WalkableWorldControl::CreateMapTileObjects();

		// Remove cloud objects from tiles - now handled by sky system
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[10] = typeof(WallObject);
	}

	void IcarusWorld::Update(GameTime *time)
	{
		WalkableWorldControl::Update(time);

		WalkableWorldControl *walkableWorld = dynamic_cast<WalkableWorldControl*>(getWorld());
		if (walkableWorld != nullptr)
		{
			// _cloudLight.Position = walkableWorld.Walker.Position;
			// _jointThunder.Position = walkableWorld.Walker.Position;
		}
	}

	void IcarusWorld::Draw(GameTime *time)
	{
		getGraphicsDevice()->Clear(CLEAR_COLOR);
		WalkableWorldControl::Draw(time);
	}
}
