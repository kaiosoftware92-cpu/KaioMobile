#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(122, "Swamp of Darkness")] public class SwampOfDarknessWorld : WalkableWorldControl
	class SwampOfDarknessWorld : public WalkableWorldControl
	{
	public:
		SwampOfDarknessWorld(); // SWAMP OF DARKNESS

		void AfterLoad() override;
	};
}
