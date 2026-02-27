#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(139, "Boss Battle Zone")] public class BossBattleZoneWorld : WalkableWorldControl
	class BossBattleZoneWorld : public WalkableWorldControl
	{
	public:
		BossBattleZoneWorld(); // BOSS BATTLE ZONE

		void AfterLoad() override;
	};
}
