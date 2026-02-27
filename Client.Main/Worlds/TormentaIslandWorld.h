#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(141, "Tormenta Island")] public class TormentaIslandWorld : WalkableWorldControl
	class TormentaIslandWorld : public WalkableWorldControl
	{
	public:
		TormentaIslandWorld(); // TORMENTA ISLAND

		void AfterLoad() override;
	};
}
