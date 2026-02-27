#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(137, "Kanturu Undergrounds")] public class KanturuUndergroundsWorld : WalkableWorldControl
	class KanturuUndergroundsWorld : public WalkableWorldControl
	{
	public:
		KanturuUndergroundsWorld(); // KANTURU UNDERGROUNDS

		void AfterLoad() override;
	};
}
