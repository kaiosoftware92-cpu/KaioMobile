#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(37, "Kanturu")] public class KanturuWorld : WalkableWorldControl
	class KanturuWorld : public WalkableWorldControl
	{
	public:
		KanturuWorld(); // KANTURU (RUINS)

		void AfterLoad() override;
	};
}
