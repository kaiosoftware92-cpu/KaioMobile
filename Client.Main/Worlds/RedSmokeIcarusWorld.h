#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(132, "Red Smoke Icarus")] public class RedSmokeIcarusWorld : WalkableWorldControl
	class RedSmokeIcarusWorld : public WalkableWorldControl
	{
	public:
		RedSmokeIcarusWorld(); // RED SMOKE ICARUS

		void AfterLoad() override;
	};
}
