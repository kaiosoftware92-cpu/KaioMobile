#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(81, "Karutan 2")] public class Karutan2World : WalkableWorldControl
	class Karutan2World : public WalkableWorldControl
	{
	public:
		Karutan2World(); // KARUTAN 2

		void AfterLoad() override;
	};
}
