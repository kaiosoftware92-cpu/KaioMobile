#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(138, "Ignis Volcano")] public class IgnisVolcanoWorld : WalkableWorldControl
	class IgnisVolcanoWorld : public WalkableWorldControl
	{
	public:
		IgnisVolcanoWorld(); // IGNIS VOLCANO

		void AfterLoad() override;
	};
}
