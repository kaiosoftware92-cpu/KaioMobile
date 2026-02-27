#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(32, "Devil Square")] public class DevilSquareWorld : WalkableWorldControl
	class DevilSquareWorld : public WalkableWorldControl
	{
	public:
		DevilSquareWorld(); // DEVIL SQUARE - World10 folder, OpenMU uses mapId 32

		void AfterLoad() override;
	};
}
