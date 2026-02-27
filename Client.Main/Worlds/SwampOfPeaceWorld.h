#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(56, "Swamp of Peace")] public class SwampOfPeaceWorld : WalkableWorldControl
	class SwampOfPeaceWorld : public WalkableWorldControl
	{
	public:
		SwampOfPeaceWorld(); // SWAMP OF PEACE (CALMNESS)

		void AfterLoad() override;
	};
}
