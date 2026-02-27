#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(120, "Deep Dungeon 5")] public class DeepDungeon5World : WalkableWorldControl
	class DeepDungeon5World : public WalkableWorldControl
	{
	public:
		DeepDungeon5World(); // DEEP DUNGEON 05

		void AfterLoad() override;
	};
}
