#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(41, "Balgass Barracks")] public class BalgassBarracksWorld : WalkableWorldControl
	class BalgassBarracksWorld : public WalkableWorldControl
	{
	public:
		BalgassBarracksWorld(); // BARRACKS (BALGASS BARRACKS)

		void AfterLoad() override;
	};
}
