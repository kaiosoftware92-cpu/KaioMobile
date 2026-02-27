#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(113, "Nixies Lake")] public class NixiesLakeWorld : WalkableWorldControl
	class NixiesLakeWorld : public WalkableWorldControl
	{
	public:
		NixiesLakeWorld(); // NIXIES LAKE

		void AfterLoad() override;
	};
}
