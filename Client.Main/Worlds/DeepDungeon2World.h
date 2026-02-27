#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(117, "Deep Dungeon 2")] public class DeepDungeon2World : WalkableWorldControl
	class DeepDungeon2World : public WalkableWorldControl
	{
	public:
		DeepDungeon2World(); // DEEP DUNGEON 02

		void AfterLoad() override;
	};
}
