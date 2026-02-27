#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(129, "Abyss of Atlans 2")] public class AbyssOfAtlans2World : WalkableWorldControl
	class AbyssOfAtlans2World : public WalkableWorldControl
	{
	public:
		AbyssOfAtlans2World(); // ABYSS OF ATLANS 02

		void AfterLoad() override;
	};
}
