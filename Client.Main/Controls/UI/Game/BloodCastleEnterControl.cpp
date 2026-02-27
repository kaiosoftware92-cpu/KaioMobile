//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BloodCastleEnterControl.h"
#include "../../../MuGame.h"
#include "../RequestDialog.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Controls::UI::Game
{

Color *const BloodCastleEnterControl::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const BloodCastleEnterControl::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const BloodCastleEnterControl::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const BloodCastleEnterControl::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const BloodCastleEnterControl::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const BloodCastleEnterControl::Theme::Accent = new Color(212, 175, 85);
Color *const BloodCastleEnterControl::Theme::AccentBright = new Color(255, 215, 120);
Color *const BloodCastleEnterControl::Theme::AccentDim = new Color(140, 115, 55);
Color *const BloodCastleEnterControl::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const BloodCastleEnterControl::Theme::Secondary = new Color(90, 140, 200);
Color *const BloodCastleEnterControl::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const BloodCastleEnterControl::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const BloodCastleEnterControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const BloodCastleEnterControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const BloodCastleEnterControl::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const BloodCastleEnterControl::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const BloodCastleEnterControl::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const BloodCastleEnterControl::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const BloodCastleEnterControl::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const BloodCastleEnterControl::Theme::TextWhite = new Color(240, 240, 245);
Color *const BloodCastleEnterControl::Theme::TextGold = new Color(255, 220, 130);
Color *const BloodCastleEnterControl::Theme::TextGray = new Color(160, 165, 175);
Color *const BloodCastleEnterControl::Theme::TextDark = new Color(100, 105, 115);
Color *const BloodCastleEnterControl::Theme::Success = new Color(80, 200, 120);
Color *const BloodCastleEnterControl::Theme::Warning = new Color(240, 180, 60);
Color *const BloodCastleEnterControl::Theme::Danger = new Color(220, 80, 80);
BloodCastleEnterControl *BloodCastleEnterControl::_instance;
const std::vector<std::wstring> BloodCastleEnterControl::InstructionLines = {L"Enter with an Invisibility Cloak ticket matching your gate level.", L"Only the highlighted gate matches your level.", L"Each gate corresponds to a specific level range.", L"Special classes (Dark Lord, Dark, Rage Fighter) have different level requirements."};

	BloodCastleEnterControl::BloodCastleEnterControl()
	{
		Point tempVar(WINDOW_WIDTH, WINDOW_HEIGHT);
		setControlSize(&tempVar);
		setViewSize(getControlSize());
		setAutoViewSize(false);
		setInteractive(true);
		setVisible(false);
		setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter);

		BuildLayoutMetrics();
		EnsureCharacterState();
	}

	bool BloodCastleEnterControl::getNonDisposable() const
	{
		return true;
	}

	BloodCastleEnterControl *BloodCastleEnterControl::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new BloodCastleEnterControl();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BloodCastleEnterControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
		_font = GraphicsManager::getInstance()->getFont();
		InvalidateStaticSurface();
	}

	void BloodCastleEnterControl::Update(GameTime *gameTime)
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
		HandleWindowDrag(mousePos);
		HandleInput(mousePos);

		if (_mouseCaptured && MuGame::getInstance()->getUiMouseState()->LeftButton == ButtonState::Pressed)
		{
			getScene() == nullptr ? nullptr : getScene()->SetMouseInputConsumed();
		}
	}

	void BloodCastleEnterControl::Draw(GameTime *gameTime)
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

	BloodCastleEnterControl::~BloodCastleEnterControl()
	{
		delete _staticSurface;
		delete _font;
		delete _headerRect;
		delete _contentRect;
		delete _instructionRect;
		delete _entryListRect;
		delete _footerRect;
		delete _closeButtonRect;
		delete _dragOffset;
		delete _characterState;
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
		_staticSurface == nullptr ? nullptr : _staticSurface->Dispose();
		_staticSurface = nullptr;

		if (_characterState != nullptr)
		{
			_characterState->InventoryChanged->removeListener(L"OnInventoryChanged");
		}
	}

	void BloodCastleEnterControl::ShowWindow()
	{
		EnsureCharacterState();
		RefreshEntryOptions();
		setVisible(true);
		BringToFront();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
