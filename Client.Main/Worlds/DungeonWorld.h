#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Worlds::Dungeon;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(1, "Dungeon")] public class DungeonWorld : WalkableWorldControl
	class DungeonWorld : public WalkableWorldControl
	{
	public:
		DungeonWorld();

		void AfterLoad() override;

	protected:
		void CreateMapTileObjects() override;
	};
}
