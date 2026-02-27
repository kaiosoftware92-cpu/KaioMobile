#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(133, "Temple of Arnil")] public class TempleOfArnilWorld : WalkableWorldControl
	class TempleOfArnilWorld : public WalkableWorldControl
	{
	public:
		TempleOfArnilWorld(); // TEMPLE OF ARNIL (ARENIL TEMPLE)

		void AfterLoad() override;
	};
}
