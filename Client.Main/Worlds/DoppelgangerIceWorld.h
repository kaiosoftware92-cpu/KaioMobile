#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(65, "Doppelganger Ice Zone")] public class DoppelgangerIceWorld : WalkableWorldControl
	class DoppelgangerIceWorld : public WalkableWorldControl
	{
	public:
		DoppelgangerIceWorld(); // DOPPELGANGER ICEZONE (SNOW)

		void AfterLoad() override;
	};
}
