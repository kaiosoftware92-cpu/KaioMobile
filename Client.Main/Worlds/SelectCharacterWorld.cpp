#include "SelectCharacterWorld.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{

	SelectCharacterWorld::SelectCharacterWorld() : WorldControl(75)
	{
		Camera::getInstance()->setViewFar(5000.0f);
		Vector3 tempVar(9858, 18813, 700);
		Camera::getInstance()->setPosition(&tempVar);
		Vector3 tempVar2(7200, 19550, 550);
		Camera::getInstance()->setTarget(&tempVar2);
	}

	void SelectCharacterWorld::Update(GameTime *time)
	{
		WorldControl::Update(time);
	}
}
