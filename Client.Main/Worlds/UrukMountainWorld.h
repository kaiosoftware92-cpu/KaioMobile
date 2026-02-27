#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(100, "Uruk Mountain")] public class UrukMountainWorld : WalkableWorldControl
	class UrukMountainWorld : public WalkableWorldControl
	{
	public:
		UrukMountainWorld(); // URUK MOUNTAIN (AKERON PART)

		void AfterLoad() override;
	};
}
