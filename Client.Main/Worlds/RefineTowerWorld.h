#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(39, "Refine Tower")] public class RefineTowerWorld : WalkableWorldControl
	class RefineTowerWorld : public WalkableWorldControl
	{
	public:
		RefineTowerWorld(); // REFINE TOWER

		void AfterLoad() override;
	};
}
