#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(42, "Balgass Refuge")] public class BalgassRefugeWorld : WalkableWorldControl
	class BalgassRefugeWorld : public WalkableWorldControl
	{
	public:
		BalgassRefugeWorld(); // REFUGE (BALGASS RESTING PLACE)

		void AfterLoad() override;
	};
}
