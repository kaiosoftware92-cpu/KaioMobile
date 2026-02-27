#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(93, "Uruk Mountain 3")] public class UrukMountain3World : WalkableWorldControl
	class UrukMountain3World : public WalkableWorldControl
	{
	public:
		UrukMountain3World();

		void AfterLoad() override;
	};
}
