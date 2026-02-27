#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(34, "Crywolf")] internal class CrywolfWorld : WalkableWorldControl
	class CrywolfWorld : public WalkableWorldControl
	{
	public:
		CrywolfWorld(); // CRYWOLF

		void AfterLoad() override;
	};
}
