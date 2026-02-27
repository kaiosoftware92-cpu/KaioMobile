#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(38, "Kanturu Remain")] public class KanturuRemainWorld : WalkableWorldControl
	class KanturuRemainWorld : public WalkableWorldControl
	{
	public:
		KanturuRemainWorld(); // KANTURU REMAIN (RELICS)

		void AfterLoad() override;
	};
}
