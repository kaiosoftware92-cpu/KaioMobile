#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(102, "Tormented Square")] public class TormentedSquareWorld : WalkableWorldControl
	class TormentedSquareWorld : public WalkableWorldControl
	{
	public:
		TormentedSquareWorld(); // TORMENTED SQUARE

		void AfterLoad() override;
	};
}
