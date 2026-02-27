#include "HeroObject.h"

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Player
{

	HeroObject::HeroObject(AppearanceData appearance) : PlayerObject(appearance)
	{
	}

	HeroObject::~HeroObject()
	{
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}
}
