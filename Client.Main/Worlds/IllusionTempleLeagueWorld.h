#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(98, "Illusion Temple League")] public class IllusionTempleLeagueWorld : WalkableWorldControl
	class IllusionTempleLeagueWorld : public WalkableWorldControl
	{
	public:
		IllusionTempleLeagueWorld(); // ILLUSION TEMPLE LEAGUE

		void AfterLoad() override;
	};
}
