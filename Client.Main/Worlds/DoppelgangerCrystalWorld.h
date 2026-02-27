#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(68, "Doppelganger Crystal Cave")] public class DoppelgangerCrystalWorld : WalkableWorldControl
	class DoppelgangerCrystalWorld : public WalkableWorldControl
	{
	public:
		DoppelgangerCrystalWorld(); // DOPPELGANGER CRYSTALCAVE (CRYSTALS)

		void AfterLoad() override;
	};
}
