#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(142, "Doppelganger Ice Zone (New)")] public class DoppelgangerIceNewWorld : WalkableWorldControl
	class DoppelgangerIceNewWorld : public WalkableWorldControl
	{
	public:
		DoppelgangerIceNewWorld();

		void AfterLoad() override;
	};
}
