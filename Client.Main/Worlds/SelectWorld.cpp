#include "SelectWorld.h"
#include "../MuGame.h"
#include "../Constants.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Worlds::SelectWrold;
using namespace Client::Main::Scenes::SelectCharacter;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Worlds
{

	Vector3 *SelectWorld::getCharacterDisplayPosition() const
	{
		return _characterDisplayPosition;
	}

	Vector3 *SelectWorld::getCharacterDisplayAngle() const
	{
		return _characterDisplayAngle;
	}

	SelectWorld::SelectWorld() : WorldControl(94)
	{
		setEnableShadows(false);
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _logger = MuGame.AppLoggerFactory == null ? null : MuGame.AppLoggerFactory.CreateLogger<SelectWorld>() ?? throw new System.InvalidOperationException("LoggerFactory not initialized in MuGame");
		_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : ((MuGame::getAppLoggerFactory()->CreateLogger<SelectWorld*>()) != nullptr) ? MuGame::getAppLoggerFactory()->CreateLogger<SelectWorld*>() : throw System::InvalidOperationException(L"LoggerFactory not initialized in MuGame");
		Camera::getInstance()->setViewFar(5500.0f);
	}

	void SelectWorld::SetController(CharacterSelectionController *controller)
	{
		_controller = controller;
	}

	void SelectWorld::CreateMapTileObjects()
	{
		WorldControl::CreateMapTileObjects();
		getMapTileObjects()[14] = std::type_info();
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[71] = typeof(BlendedObjects);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[11] = typeof(BlendedObjects);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[36] = typeof(LightObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[25] = typeof(BlendedObjects);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[33] = typeof(BlendedObjects);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[30] = typeof(BlendedObjects);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[31] = typeof(FlowersObject2);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[34] = typeof(FlowersObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[26] = typeof(WaterFallObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[24] = typeof(WaterFallObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[54] = typeof(WaterSplashObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[55] = typeof(WaterSplashObject);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		getMapTileObjects()[56] = typeof(WaterSplashObject);
	}

	void SelectWorld::AfterLoad()
	{
		WorldControl::AfterLoad();

		// water animation parameters
		getTerrain()->setWaterSpeed(0.05f);
		getTerrain()->setDistortionAmplitude(0.2f);
		getTerrain()->setDistortionFrequency(1.0f);

		Vector3 tempVar(14229.295898f, 12340.358398f, 380);
		Camera::getInstance()->setTarget(&tempVar);
		Camera::getInstance()->setFOV(29 * Constants::FOV_SCALE);
	}

	void SelectWorld::Update(GameTime *time)
	{
		WorldControl::Update(time);
		if (!getVisible())
		{
			return;
		}

		// Update label positions using controller data
		if (getStatus() == GameControlStatus::Ready && _controller != nullptr)
		{
			for (auto : *_controller->getLabels())
			{
				if (player::Status != GameControlStatus::Ready || player::Hidden)
				{
					label->Visible = false;
					continue;
				}

				auto head = new Vector3(player::WorldPosition::Translation::X, player::WorldPosition::Translation::Y, player::BoundingBoxWorld::Min::Z - 20);

				auto sp = getGraphicsDevice()->Viewport.Project(head, Camera::getInstance()->getProjection(), Camera::getInstance()->getView(), Matrix::Identity);

				if (sp->Z is <0 or_Keyword*> 1)
				{
					label->Visible = false;

//C# TO C++ CONVERTER TODO TASK: A 'delete head' statement was not added since head was passed to a method or constructor. Handle memory management manually.
					continue;
				}

				auto font = GraphicsManager::getInstance()->getFont();
				float k = label::FontSize / Constants::BASE_FONT_SIZE;
				Vector2 *s = font->MeasureString(label->Text) * k;

				Point tempVar(static_cast<int>(sp->X), static_cast<int>(sp->Y));
				auto virtualPos = UiScaler::ToVirtual(&tempVar);

				label->X = static_cast<int>(virtualPos->X - s->X / 2.0f);
				label->Y = static_cast<int>(virtualPos->Y - s->Y - 4);
				label->ControlSize = new Point(static_cast<int>(s->X), static_cast<int>(s->Y));
				label->Visible = true;

//C# TO C++ CONVERTER TODO TASK: A 'delete head' statement was not added since head was passed to a method or constructor. Handle memory management manually.
			}
		}

		// Debug key handling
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

	void SelectWorld::Draw(GameTime *gameTime)
	{
		// Ensure correct render states for DirectX (and OpenGL for consistency)
		auto gd = GraphicsManager::getInstance()->getGraphicsDevice();
		gd->BlendState = BlendState::AlphaBlend;
		gd->DepthStencilState = DepthStencilState::Default;
		gd->SamplerStates[0] = SamplerState::LinearClamp;

		WorldControl::Draw(gameTime);
	}
}
