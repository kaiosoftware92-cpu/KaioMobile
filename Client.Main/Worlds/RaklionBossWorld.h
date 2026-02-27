#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(58, "Raklion Boss")] public class RaklionBossWorld : WalkableWorldControl
	class RaklionBossWorld : public WalkableWorldControl
	{
	public:
		RaklionBossWorld(); // RAKLION BOSS (SELUPAM)

		void AfterLoad() override;
	};
}
