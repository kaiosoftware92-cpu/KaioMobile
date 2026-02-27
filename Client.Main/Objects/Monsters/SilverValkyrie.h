#pragma once

#include "Valkyrie.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(52, "Silver Valkyrie")] public class SilverValkyrie : Valkyrie
	class SilverValkyrie : public Valkyrie // Inherits from Valkyrie
	{
	public:
		SilverValkyrie();
		// Sounds are inherited from Valkyrie
	};
}
