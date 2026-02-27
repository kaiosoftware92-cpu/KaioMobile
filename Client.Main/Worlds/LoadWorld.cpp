#include "LoadWorld.h"
#include "../MuGame.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Worlds
{

ILogger *const LoadWorld::_logger = Microsoft::Extensions->Logging.LoggerFactory.Create([&] (std::any builder)
{
})->CreateLogger<LoadWorld*>();

	LoadWorld::LoadWorld() : WorldControl(-1)
	{
		Camera::getInstance()->setViewFar(50000.0f);
	}

	void LoadWorld::CreateMapTileObjects()
	{
		// base.CreateMapTileObjects();
	}

	void LoadWorld::AfterLoad()
	{
		WorldControl::AfterLoad();

		// water animation parameters
		// Terrain.WaterSpeed = 0.05f;             // Example: faster water movement
		// Terrain.DistortionAmplitude = 0.2f;      // Example: stronger distortion
		// Terrain.DistortionFrequency = 1.0f;      // Example: lower frequency for distortion

		// TODO: We need fix CameraAnglePosition load
		Vector3 tempVar(0, 0, 650);
		Camera::getInstance()->setTarget(Camera::getInstance()->getTarget() + &tempVar);
	}

	void LoadWorld::Update(GameTime *time)
	{
		WorldControl::Update(time);


		if (MuGame::getInstance()->getPrevKeyboard()->IsKeyDown(Keys->Delete) && MuGame::getInstance()->getKeyboard()->IsKeyUp(Keys->Delete))
		{
			if (getObjects()->getCount() > 0)
			{
				auto obj = getObjects()[0];
				_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Removing obj: {0} -> {1}", obj->Type, obj->ObjectName));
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
