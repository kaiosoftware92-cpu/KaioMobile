#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(80, "Karutan")] public class Karutan1World : WalkableWorldControl
	class Karutan1World : public WalkableWorldControl
	{
	public:
		Karutan1World(); // KARUTAN

		void AfterLoad() override;
	};
}
