#pragma once

#include "Shadow.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(39, "Poison Shadow")] public class PoisonShadow : ShadowMonster
	class PoisonShadow : public ShadowMonster // Inherits from ShadowMonster
	{
	public:
		PoisonShadow();

		// Load() and sound methods inherited from ShadowMonster
		// Sounds are inherited from ShadowMonster
	};
}
