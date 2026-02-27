#include "KanturuRemainWorld.h"
#include "../MuGame.h"
#include "../Core/Client/ClientEnums.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

	KanturuRemainWorld::KanturuRemainWorld() : WalkableWorldControl(39)
	{
		// World39 folder is missing TileRock05-07.ozj - map to existing rock textures
		getTerrain()->getTextureMappingFiles()[10] = L"TileRock04.OZJ";
		getTerrain()->getTextureMappingFiles()[11] = L"TileRock04.OZJ"; // Fallback for missing TileRock05
		getTerrain()->getTextureMappingFiles()[12] = L"TileRock03.OZJ"; // Fallback for missing TileRock06
		getTerrain()->getTextureMappingFiles()[13] = L"TileRock02.OZJ"; // Fallback for missing TileRock07
	}

	void KanturuRemainWorld::AfterLoad()
	{
		Vector2 *defaultSpawn = new Vector2(72, 105);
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
