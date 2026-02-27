#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(130, "Abyss of Atlans 3")] public class AbyssOfAtlans3World : WalkableWorldControl
	class AbyssOfAtlans3World : public WalkableWorldControl
	{
	public:
		AbyssOfAtlans3World(); // ABYSS OF ATLANS 03

		void AfterLoad() override;
	};
}
