//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BloodCastleResultControl.h"
#include "../../../MuGame.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Game
{

Color *const BloodCastleResultControl::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const BloodCastleResultControl::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const BloodCastleResultControl::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const BloodCastleResultControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const BloodCastleResultControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const BloodCastleResultControl::Theme::Accent = new Color(212, 175, 85);
Color *const BloodCastleResultControl::Theme::TextWhite = new Color(240, 240, 245);
Color *const BloodCastleResultControl::Theme::Success = new Color(128, 255, 128);
Color *const BloodCastleResultControl::Theme::Failure = new Color(255, 128, 128);
Color *const BloodCastleResultControl::Theme::ExpColor = new Color(210, 255, 210);
Color *const BloodCastleResultControl::Theme::ZenColor = new Color(255, 210, 210);
Color *const BloodCastleResultControl::Theme::ScoreColor = new Color(210, 210, 255);
BloodCastleResultControl *BloodCastleResultControl::_instance;

	BloodCastleResultControl::BloodCastleResultControl()
	{
		Point tempVar(WINDOW_WIDTH, WINDOW_HEIGHT);
		setControlSize(&tempVar);
		setViewSize(getControlSize());
		setAutoViewSize(false);
		setInteractive(true);
		setVisible(false);
		setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter);

		_closeButtonRect = new Rectangle(WINDOW_WIDTH - 38, 10, 26, 22);
	}

	bool BloodCastleResultControl::getNonDisposable() const
	{
		return true;
	}

	BloodCastleResultControl *BloodCastleResultControl::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new BloodCastleResultControl();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BloodCastleResultControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
		_font = GraphicsManager::getInstance()->getFont();
		InvalidateStaticSurface();
	}

	void BloodCastleResultControl::Update(GameTime *gameTime)
	{
		if (!getVisible())
		{
			return;
		}
		UIControl::Update(gameTime);

		if (MuGame::getInstance()->getKeyboard()->IsKeyDown(Keys->Escape) && MuGame::getInstance()->getPrevKeyboard()->IsKeyUp(Keys->Escape))
		{
			CloseWindow();
			return;
		}

		Point *mousePos = MuGame::getInstance()->getUiMouseState()->Position;
		UpdateHoverStates(mousePos);
		HandleInput(mousePos);

		if (_mouseCaptured && MuGame::getInstance()->getUiMouseState()->LeftButton == ButtonState::Pressed)
		{
			getScene() == nullptr ? nullptr : getScene()->SetMouseInputConsumed();
		}
	}

	void BloodCastleResultControl::Draw(GameTime *gameTime)
	{
		if (!getVisible() || getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		EnsureStaticSurface();

		auto sb = GraphicsManager::getInstance()->getSprite();
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var scope = new SpriteBatchScope(sb, SpriteSortMode.Deferred, BlendState.AlphaBlend, GraphicsManager.GetQualityLinearSamplerState(), transform: UiScaler.SpriteTransform);
		{
			auto scope = SpriteBatchScope(sb, SpriteSortMode::Deferred, BlendState::AlphaBlend, GraphicsManager::GetQualityLinearSamplerState(), nullptr, nullptr, nullptr, std::make_optional(UiScaler::getSpriteTransform()));;
        
			sb->Draw(_staticSurface, getDisplayRectangle(), Color::White * getAlpha());
			DrawDynamicContent(sb);
		}
	}

	BloodCastleResultControl::~BloodCastleResultControl()
	{
		delete _staticSurface;
		delete _font;
		delete _closeButtonRect;
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
		_staticSurface == nullptr ? nullptr : _staticSurface->Dispose();
		_staticSurface = nullptr;
	}

	void BloodCastleResultControl::ShowResult(bool success, unsigned long long experience, int zen, int score)
	{
		_success = success;
		_experience = experience;
		_zen = zen;
		_score = score;
		InvalidateStaticSurface();
		setVisible(true);
		BringToFront();
	}

	void BloodCastleResultControl::CloseWindow()
	{
		setVisible(false);
		_mouseCaptured = false;
		_closePressed = false;
	}

	void BloodCastleResultControl::EnsureStaticSurface()
	{
		if (!_staticSurfaceDirty && _staticSurface != nullptr && !_staticSurface->IsDisposed)
		{
			return;
		}

		auto gd = GraphicsManager::getInstance() == nullptr ? nullptr : GraphicsManager::getInstance()->getGraphicsDevice();
		if (gd == nullptr)
		{
			return;
		}

		_staticSurface == nullptr ? nullptr : _staticSurface->Dispose();
		_staticSurface = new RenderTarget2D(gd, getControlSize()->X, getControlSize()->Y, false, SurfaceFormat::Color, DepthFormat::None);

		auto prev = gd->GetRenderTargets();
		gd->SetRenderTarget(_staticSurface);
		gd->Clear(Color::Transparent);

		auto sb = GraphicsManager::getInstance()->getSprite();
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(sb, SpriteSortMode.Deferred, BlendState.AlphaBlend))
		{
			SpriteBatchScope tempVar = SpriteBatchScope(sb, SpriteSortMode::Deferred, BlendState::AlphaBlend);
			DrawStaticElements(sb);
		}

		gd->SetRenderTargets(prev);
		_staticSurfaceDirty = false;
	}

	void BloodCastleResultControl::InvalidateStaticSurface()
	{
		_staticSurfaceDirty = true;
	}

	void BloodCastleResultControl::DrawStaticElements(SpriteBatch *sb)
	{
		auto pixel = GraphicsManager::getInstance()->getPixel();
		if (pixel == nullptr)
		{
			return;
		}

		auto windowRect = new Rectangle(0, 0, getControlSize()->X, getControlSize()->Y);

		// Background

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
