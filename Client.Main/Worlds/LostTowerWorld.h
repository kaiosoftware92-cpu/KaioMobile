#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Worlds::LostTower;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(4, "Lost Tower")] public class LostTowerWorld : WalkableWorldControl
	class LostTowerWorld : public WalkableWorldControl
	{
	public:
		LostTowerWorld();

		void AfterLoad() override;

	protected:
		void CreateMapTileObjects() override;
	};
}
