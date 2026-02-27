#include "LoginWorld.h"
#include "../Constants.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Objects::Worlds::Login;

namespace Client::Main::Worlds
{

	LoginWorld::LoginWorld() : TourWorldControl(worldIndex: 74)
	{
		Camera::getInstance()->setViewFar(2500.0f);
		Camera::getInstance()->setViewNear(1);
		Camera::getInstance()->setFOV(65.0f * Constants::FOV_SCALE);
	}

	void LoginWorld::CreateMapTileObjects()
	{
		TourWorldControl::CreateMapTileObjects();
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		MapTileObjects[37] = typeof(TorchObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		MapTileObjects[79] = typeof(StatueTorchObject);
	}
}
