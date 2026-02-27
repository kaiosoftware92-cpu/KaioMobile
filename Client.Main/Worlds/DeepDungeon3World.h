#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(118, "Deep Dungeon 3")] public class DeepDungeon3World : WalkableWorldControl
	class DeepDungeon3World : public WalkableWorldControl
	{
	public:
		DeepDungeon3World(); // DEEP DUNGEON 03

		void AfterLoad() override;
	};
}
