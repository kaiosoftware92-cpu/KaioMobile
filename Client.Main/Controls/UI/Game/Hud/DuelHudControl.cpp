//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DuelHudControl.h"
#include "../../../../MuGame.h"
#include "../../../../Core/Client/CharacterState.h"
#include "../../../../Controllers/GraphicsManager.h"

using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Hud
{

Color *const DuelHudControl::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const DuelHudControl::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const DuelHudControl::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const DuelHudControl::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const DuelHudControl::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const DuelHudControl::Theme::Accent = new Color(212, 175, 85);
Color *const DuelHudControl::Theme::AccentBright = new Color(255, 215, 120);
Color *const DuelHudControl::Theme::AccentDim = new Color(140, 115, 55);
Color *const DuelHudControl::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const DuelHudControl::Theme::Secondary = new Color(90, 140, 200);
Color *const DuelHudControl::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const DuelHudControl::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const DuelHudControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const DuelHudControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const DuelHudControl::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const DuelHudControl::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const DuelHudControl::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const DuelHudControl::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const DuelHudControl::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const DuelHudControl::Theme::TextWhite = new Color(240, 240, 245);
Color *const DuelHudControl::Theme::TextGold = new Color(255, 220, 130);
Color *const DuelHudControl::Theme::TextGray = new Color(160, 165, 175);
Color *const DuelHudControl::Theme::TextDark = new Color(100, 105, 115);
Color *const DuelHudControl::Theme::Success = new Color(80, 200, 120);
Color *const DuelHudControl::Theme::Warning = new Color(240, 180, 60);
Color *const DuelHudControl::Theme::Danger = new Color(220, 80, 80);

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public DuelHudControl(CharacterState characterState)
	DuelHudControl::DuelHudControl(CharacterState *characterState) : _characterState((characterState != nullptr) ? characterState : throw std::invalid_argument("characterState"))
	{

		setAlign(ControlAlign::Top | ControlAlign::HorizontalCenter);
		setMargin(Margin());
		getMargin().Top = 8;
		setAutoViewSize(false);
		Point tempVar(WIDTH, HEIGHT);
		setViewSize(&tempVar);
		setControlSize(getViewSize());
		setInteractive(false);
		setBackgroundColor(Color::Transparent);
		setBorderColor(Color::Transparent);
		setVisible(false);

		_characterState->DuelStateChanged->addListener(L"OnDuelStateChanged", [&] () {OnDuelStateChanged();});
	}

	DuelHudControl::~DuelHudControl()
	{
		delete _characterState;
		_characterState->DuelStateChanged->removeListener(L"OnDuelStateChanged");
		!_staticSurface ? nullptr : _staticSurface.Dispose();
		_staticSurface = std::nullopt;
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}

	void DuelHudControl::OnDuelStateChanged()
	{
		MuGame::ScheduleOnMainThread([&] ()
		{
			bool shouldBeVisible = _characterState->getIsDuelActive();
			if (getVisible() != shouldBeVisible)
			{
				setVisible(shouldBeVisible);
			}
		});
	}

	void DuelHudControl::OnScreenSizeChanged()
	{
		UIControl::OnScreenSizeChanged();
		InvalidateStaticSurface();
	}

	void DuelHudControl::Update(GameTime *gameTime)
	{
		UIControl::Update(gameTime);
		setVisible(_characterState->getIsDuelActive());
	}

	void DuelHudControl::Draw(GameTime *gameTime)
	{
		if (!getVisible())
		{
			return;
		}
		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		EnsureStaticSurface();

		auto gm = GraphicsManager::getInstance();
		auto spriteBatch = gm == nullptr ? nullptr : gm->getSprite();
		if (spriteBatch == nullptr)
		{
			return;
		}

		std::optional<SpriteBatchScope> scope;
		if (!SpriteBatchScope::getBatchIsBegun())
		{
			scope = std::make_optional(SpriteBatchScope(spriteBatch, SpriteSortMode::Deferred, BlendState::AlphaBlend, nullptr, nullptr, nullptr, nullptr, std::make_optional(UiScaler::getSpriteTransform())));
		}

		try
		{
			_font = std::make_optional(_font ? _font : GraphicsManager::getInstance()->getFont());

			if (_staticSurface && !_staticSurface.IsDisposed)
			{
				spriteBatch->Draw(_staticSurface, getDisplayRectangle(), Color::White * getAlpha());
			}

			DrawDynamic(spriteBatch);
		}
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the exception 'finally' clause:
		finally
		{
			!scope ? nullptr : scope.Dispose();
		}
	}

	void DuelHudControl::EnsureStaticSurface()
	{
		if (!_staticSurfaceDirty && _staticSurface && !_staticSurface.IsDisposed)
		{
			return;
		}

		auto gd = GraphicsManager::getInstance()->getGraphicsDevice();

		!_staticSurface ? nullptr : _staticSurface.Dispose();
		RenderTarget2D tempVar(gd, WIDTH, HEIGHT, false, SurfaceFormat::Color, DepthFormat::None);
		_staticSurface = std::make_optional(&tempVar);

		auto previousTargets = gd->GetRenderTargets();
		gd->SetRenderTarget(_staticSurface);
		gd->Clear(Color::Transparent);

		auto spriteBatch = GraphicsManager::getInstance()->getSprite();
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(spriteBatch, SpriteSortMode.Deferred, BlendState.AlphaBlend))
		{
			SpriteBatchScope tempVar2 = SpriteBatchScope(spriteBatch, SpriteSortMode::Deferred, BlendState::AlphaBlend);
			DrawStatic(spriteBatch);
		}

		gd->SetRenderTargets(previousTargets);
		_staticSurfaceDirty = false;
	}

	void DuelHudControl::InvalidateStaticSurface()
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
