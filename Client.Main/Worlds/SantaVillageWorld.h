#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(62, "Santa Village")] public class SantaVillageWorld : WalkableWorldControl
	class SantaVillageWorld : public WalkableWorldControl
	{
	public:
		SantaVillageWorld(); // SANTATOWN (SANTA VILLAGE)

		void AfterLoad() override;
	};
}
