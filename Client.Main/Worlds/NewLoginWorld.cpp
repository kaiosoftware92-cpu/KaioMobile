#include "NewLoginWorld.h"
#include "../MuGame.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Objects::Worlds::Login;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Worlds
{

ILogger *const NewLoginWorld::_logger = Microsoft::Extensions->Logging.LoggerFactory.Create([&] (std::any builder)
{
})->CreateLogger<NewLoginWorld*>();

	NewLoginWorld::NewLoginWorld() : WorldControl(95)
	{
		setEnableShadows(false);
		Camera::getInstance()->setViewFar(50000.0f);
	}

	void NewLoginWorld::CreateMapTileObjects()
	{
		WorldControl::CreateMapTileObjects();
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[5] = typeof(ShipObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[12] = typeof(ShipObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[13] = typeof(ShipObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[54] = typeof(WaterSplashObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[1] = typeof(ShipWaterPathObject);

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[18] = typeof(BlendedObjects);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[7] = typeof(BlendedObjects);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[10] = typeof(BlendedObjects);
	}

	void NewLoginWorld::AfterLoad()
	{
		WorldControl::AfterLoad();

		// water animation parameters
		getTerrain()->setWaterSpeed(0.15f); // Example: faster water movement
		getTerrain()->setDistortionAmplitude(0.2f); // Example: stronger distortion
		getTerrain()->setDistortionFrequency(1.0f); // Example: lower frequency for distortion
		getTerrain()->setWaterFlowDirection(Vector2::UnitY);

		// TODO: We need fix CameraAnglePosition load
		Vector3 tempVar(0, 0, 650);
		Camera::getInstance()->setTarget(Camera::getInstance()->getTarget() + &tempVar);
	}

	void NewLoginWorld::Update(GameTime *time)
	{
		WorldControl::Update(time);

		if (!getVisible())
		{
			return;
		}

		if (MuGame::getInstance()->getPrevKeyboard()->IsKeyDown(Keys->Delete) && MuGame::getInstance()->getKeyboard()->IsKeyUp(Keys->Delete))
		{
			if (getObjects()->getCount() > 0)
			{
				auto obj = getObjects()[0];
				_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Removing obj: {0} -> {1}", obj->getType(), obj->getObjectName()));
				getObjects()->RemoveAt(0);
			}
		}
		else if (MuGame::getInstance()->getKeyboard()->IsKeyDown(Keys->Add))
		{
			Camera::getInstance()->setViewFar(Camera::getInstance()->getViewFar() + 10);
		}
		else if (MuGame::getInstance()->getKeyboard()->IsKeyDown(Keys->Subtract))
		{
			Camera::getInstance()->setViewFar(Camera::getInstance()->getViewFar() - 10);
		}
	}
}
