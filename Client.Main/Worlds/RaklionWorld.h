#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(57, "Raklion")] public class RaklionWorld : WalkableWorldControl
	class RaklionWorld : public WalkableWorldControl
	{
	public:
		RaklionWorld(); // RAKLION

		void AfterLoad() override;
	};
}
