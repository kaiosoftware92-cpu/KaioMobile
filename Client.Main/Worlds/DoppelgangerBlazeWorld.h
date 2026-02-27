#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(66, "Doppelganger Blaze Zone")] public class DoppelgangerBlazeWorld : WalkableWorldControl
	class DoppelgangerBlazeWorld : public WalkableWorldControl
	{
	public:
		DoppelgangerBlazeWorld(); // DOPPELGANGER BLAZEZONE (VULCAN)

		void AfterLoad() override;
	};
}
