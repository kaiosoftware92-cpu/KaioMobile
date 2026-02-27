//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DevilSquareCountdownControl.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Controls::UI::Game::Hud
{

Color *const DevilSquareCountdownControl::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const DevilSquareCountdownControl::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const DevilSquareCountdownControl::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const DevilSquareCountdownControl::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const DevilSquareCountdownControl::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const DevilSquareCountdownControl::Theme::Accent = new Color(212, 175, 85);
Color *const DevilSquareCountdownControl::Theme::AccentBright = new Color(255, 215, 120);
Color *const DevilSquareCountdownControl::Theme::AccentDim = new Color(140, 115, 55);
Color *const DevilSquareCountdownControl::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const DevilSquareCountdownControl::Theme::Secondary = new Color(90, 140, 200);
Color *const DevilSquareCountdownControl::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const DevilSquareCountdownControl::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const DevilSquareCountdownControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const DevilSquareCountdownControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const DevilSquareCountdownControl::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const DevilSquareCountdownControl::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const DevilSquareCountdownControl::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const DevilSquareCountdownControl::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const DevilSquareCountdownControl::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const DevilSquareCountdownControl::Theme::TextWhite = new Color(240, 240, 245);
Color *const DevilSquareCountdownControl::Theme::TextGold = new Color(255, 220, 130);
Color *const DevilSquareCountdownControl::Theme::TextGray = new Color(160, 165, 175);
Color *const DevilSquareCountdownControl::Theme::TextDark = new Color(100, 105, 115);
Color *const DevilSquareCountdownControl::Theme::Success = new Color(80, 200, 120);
Color *const DevilSquareCountdownControl::Theme::Warning = new Color(240, 180, 60);
Color *const DevilSquareCountdownControl::Theme::Danger = new Color(220, 80, 80);
DevilSquareCountdownControl *DevilSquareCountdownControl::_instance;

	DevilSquareCountdownControl::DevilSquareCountdownControl()
	{
		setAlign(ControlAlign::Bottom | ControlAlign::HorizontalCenter);
		setMargin(Margin());
		getMargin().Bottom = 110;
		setAutoViewSize(false);
		Point tempVar(WIDTH, HEIGHT);
		setViewSize(&tempVar);
		setControlSize(getViewSize());
		setInteractive(false);
		setVisible(false);
		setBackgroundColor(Color::Transparent);
		setBorderColor(Color::Transparent);

		BuildLayoutMetrics();
	}

	bool DevilSquareCountdownControl::getNonDisposable() const
	{
		return true;
	}

	DevilSquareCountdownControl *DevilSquareCountdownControl::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new DevilSquareCountdownControl();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async System.Threading.Tasks.Task Load()
	System::Threading::Tasks::Task *DevilSquareCountdownControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
		_font = GraphicsManager::getInstance()->getFont();
		InvalidateStaticSurface();
	}

	void DevilSquareCountdownControl::Update(GameTime *gameTime)
	{
		UIControl::Update(gameTime);
		_latestTotalSeconds = static_cast<float>(gameTime->TotalGameTime.TotalSeconds);

		if (!_active)
		{
			setVisible(false);
			return;
		}

		float elapsed = _latestTotalSeconds - _startTimeSeconds;
		if (elapsed >= COUNTDOWN_SECONDS)
		{
			_active = false;
			setVisible(false);
		}
		else
		{
			setVisible(true);
		}
	}

	void DevilSquareCountdownControl::Draw(GameTime *gameTime)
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

	DevilSquareCountdownControl::~DevilSquareCountdownControl()
	{
		delete _staticSurface;
		delete _font;
		delete _state;
		delete _panelRect;
		delete _headerRect;
		_staticSurface == nullptr ? nullptr : _staticSurface->Dispose();
		_staticSurface = nullptr;
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}

	void DevilSquareCountdownControl::StartCountdown(UpdateMiniGameState::MiniGameTypeState *state)
	{
		_state = state;
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//			_messageTemplate = state switch
	//			{
	//				UpdateMiniGameState.MiniGameTypeState.DevilSquareClosed => "You will enter Devil Square (in {0} seconds).",
	//				UpdateMiniGameState.MiniGameTypeState.DevilSquareOpened => "The gate of Devil Square will close down in {0} seconds.",
	//				UpdateMiniGameState.MiniGameTypeState.DevilSquareRunning => "The gate of Devil Square is closing down ({0} seconds remaining).",
	//				_ => string.Empty
	//			};

		if (_messageTemplate.empty())
		{
			_active = false;
			setVisible(false);
			return;
		}

		_startTimeSeconds = _latestTotalSeconds;
		_active = true;
		setVisible(true);
	}

	void DevilSquareCountdownControl::OnScreenSizeChanged()
	{
		UIControl::OnScreenSizeChanged();
		InvalidateStaticSurface();
	}

	void DevilSquareCountdownControl::BuildLayoutMetrics()
	{
		_panelRect = new Rectangle(0, 0, getControlSize()->X, getControlSize()->Y);
		_headerRect = new Rectangle(PANEL_PADDING, 6, getControlSize()->X - PANEL_PADDING * 2, HEADER_HEIGHT);
	}

	void DevilSquareCountdownControl::EnsureStaticSurface()
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
