#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(114, "Loren Market")] public class LorenMarketWorld : WalkableWorldControl
	class LorenMarketWorld : public WalkableWorldControl
	{
	public:
		LorenMarketWorld(); // LOREN MARKET & EVENT SQUARE (02)

		void AfterLoad() override;
	};
}
