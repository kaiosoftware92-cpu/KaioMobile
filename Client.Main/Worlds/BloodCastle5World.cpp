#include "BloodCastle5World.h"
#include "../MuGame.h"
#include "../Core/Client/ClientEnums.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

	BloodCastle5World::BloodCastle5World() : WalkableWorldControl(12)
	{
		setBackgroundMusicPath(L"Sound/iBloodCastle.wav");
		setName(L"Blood Castle 5");
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BloodCastle5World::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await WalkableWorldControl::Load();
	}

	void BloodCastle5World::AfterLoad()
	{
		Vector2 *defaultSpawn = new Vector2(13, 9);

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

		WalkableWorldControl::AfterLoad();

//C# TO C++ CONVERTER TODO TASK: A 'delete defaultSpawn' statement was not added since defaultSpawn was assigned to another object. Handle memory management manually.
	}
}
