#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(119, "Deep Dungeon 4")] public class DeepDungeon4World : WalkableWorldControl
	class DeepDungeon4World : public WalkableWorldControl
	{
	public:
		DeepDungeon4World(); // DEEP DUNGEON 04

		void AfterLoad() override;
	};
}
