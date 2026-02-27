#pragma once

#include "Bahamut.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(51, "Great Bahamut")] public class GreatBahamut : Bahamut
	class GreatBahamut : public Bahamut // Inherits from Bahamut
	{
	public:
		GreatBahamut();
		// Load() and sounds inherited
	};
}
