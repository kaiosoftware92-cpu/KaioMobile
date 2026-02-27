//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DevilSquareEnterControl.h"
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

Color *const DevilSquareEnterControl::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const DevilSquareEnterControl::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const DevilSquareEnterControl::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const DevilSquareEnterControl::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const DevilSquareEnterControl::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const DevilSquareEnterControl::Theme::Accent = new Color(212, 175, 85);
Color *const DevilSquareEnterControl::Theme::AccentBright = new Color(255, 215, 120);
Color *const DevilSquareEnterControl::Theme::AccentDim = new Color(140, 115, 55);
Color *const DevilSquareEnterControl::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const DevilSquareEnterControl::Theme::Secondary = new Color(90, 140, 200);
Color *const DevilSquareEnterControl::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const DevilSquareEnterControl::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const DevilSquareEnterControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const DevilSquareEnterControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const DevilSquareEnterControl::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const DevilSquareEnterControl::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const DevilSquareEnterControl::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const DevilSquareEnterControl::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const DevilSquareEnterControl::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const DevilSquareEnterControl::Theme::TextWhite = new Color(240, 240, 245);
Color *const DevilSquareEnterControl::Theme::TextGold = new Color(255, 220, 130);
Color *const DevilSquareEnterControl::Theme::TextGray = new Color(160, 165, 175);
Color *const DevilSquareEnterControl::Theme::TextDark = new Color(100, 105, 115);
Color *const DevilSquareEnterControl::Theme::Success = new Color(80, 200, 120);
Color *const DevilSquareEnterControl::Theme::Warning = new Color(240, 180, 60);
Color *const DevilSquareEnterControl::Theme::Danger = new Color(220, 80, 80);
DevilSquareEnterControl *DevilSquareEnterControl::_instance;
const std::vector<std::wstring> DevilSquareEnterControl::InstructionLines = {L"Enter with a Devil's Invitation ticket.", L"Only the highlighted gate matches your level.", L"Each gate corresponds to a specific level range.", L"Entrance closes shortly before the event starts."};

	DevilSquareEnterControl::DevilSquareEnterControl()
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

	bool DevilSquareEnterControl::getNonDisposable() const
	{
		return true;
	}

	DevilSquareEnterControl *DevilSquareEnterControl::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new DevilSquareEnterControl();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *DevilSquareEnterControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
		_font = GraphicsManager::getInstance()->getFont();
		InvalidateStaticSurface();
	}

	void DevilSquareEnterControl::Update(GameTime *gameTime)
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

	void DevilSquareEnterControl::Draw(GameTime *gameTime)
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

	DevilSquareEnterControl::~DevilSquareEnterControl()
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

	void DevilSquareEnterControl::ShowWindow()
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
