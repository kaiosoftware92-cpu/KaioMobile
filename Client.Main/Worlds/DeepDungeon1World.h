#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(116, "Deep Dungeon 1")] public class DeepDungeon1World : WalkableWorldControl
	class DeepDungeon1World : public WalkableWorldControl
	{
	public:
		DeepDungeon1World(); // DEEP DUNGEON 01

		void AfterLoad() override;
	};
}
