#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(67, "Doppelganger Underwater")] public class DoppelgangerUnderwaterWorld : WalkableWorldControl
	class DoppelgangerUnderwaterWorld : public WalkableWorldControl
	{
	public:
		DoppelgangerUnderwaterWorld(); // DOPPELGANGER UNDERWATER (SEA)

		void AfterLoad() override;
	};
}
