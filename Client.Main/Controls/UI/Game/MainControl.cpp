//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MainControl.h"
#include "../../GameControl.h"
#include "../UIControl.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game::Hud;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Scenes;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Game
{

	std::wstring MainControl::getLayoutJsonResource() const
	{
		return L"Client.Main.Controls.UI.Game.Layouts.MainLayout.json";
	}

	std::wstring MainControl::getTextureRectJsonResource() const
	{
		return L"Client.Main.Controls.UI.Game.Layouts.MainRect.json";
	}

	std::wstring MainControl::getDefaultTexturePath() const
	{
		return L"Interface/GFx/main_IE.ozd";
	}

	MainControl::MainControl(CharacterState *state) : _hp(new MainHPControl();
		_hp->setName(L"HP_1")), _mp(new MainMPControl();
		_mp->setName(L"MP_1"))
		{
		// Semi-transparent hotkeys
		for (auto key : std::vector<std::wstring> {L"ActiveSkill_1", L"ActiveSkill_2", L"0", L"1", L"2", L"3", L"4", L"5"})
		{
			getAlphaOverrides()[key] = 0.7f;
		}

		// HP control
		LayoutInfo tempVar();
		_hp->setTag(&tempVar);
		_hp->getTag().ScreenX = 292;
		_hp->getTag().ScreenY = 604;
		_hp->getTag().Width = 100;
		_hp->getTag().Height = 100;
		_hp->getTag().Z = -5;
		LayoutInfo *lhp = dynamic_cast<LayoutInfo*>(_hp->getTag());
		ExtendedUIControl *extHp = dynamic_cast<ExtendedUIControl*>(_hp);
		if (extHp != nullptr && lhp != nullptr)
		{
			extHp->setRenderOrder(lhp->getZ());
		}

		// MP control
		LayoutInfo tempVar2();
		_mp->setTag(&tempVar2);
		_mp->getTag().ScreenX = 860;
		_mp->getTag().ScreenY = 604;
		_mp->getTag().Width = 100;
		_mp->getTag().Height = 100;
		_mp->getTag().Z = -5;
		LayoutInfo *lmp = dynamic_cast<LayoutInfo*>(_mp->getTag());
		ExtendedUIControl *extMp = dynamic_cast<ExtendedUIControl*>(_mp);
		if (extMp != nullptr && lmp != nullptr)
		{
			extMp->setRenderOrder(lmp->getZ());
		}

		// Initial values from CharacterState (if available)
		_hp->SetValues(static_cast<int>(state->getCurrentHp()), static_cast<int>(state->getMaxHp()));
		_mp->SetValues(static_cast<int>(state->getCurrentMana()), static_cast<int>(state->getMaxMp()));

		// Update when server sends changes
		state->HealthChanged->addListener([&] (cur, max)
		{
			_hp->SetValues(static_cast<int>(cur), static_cast<int>(max));
		});
		state->ManaChanged->addListener([&] (cur, max)
		{
			_mp->SetValues(static_cast<int>(cur), static_cast<int>(max));
		});

		getControls()->Clear();
		getControls()->Add(_mp);
		getControls()->Add(_hp);

		getControlFactories()[L"InventoryButton"] = [&] (LayoutInfo* arg) {return CreateHudButton(arg);};
		getControlFactories()[L"SettingsButton"] = [&] (LayoutInfo* arg) {return CreateHudButton(arg);};

		CreateControls();
		UpdateLayout();

//C# TO C++ CONVERTER TODO TASK: C++ has no equivalent to C# pattern variables in 'is' expressions:
//ORIGINAL LINE: if (Controls.FirstOrDefault(c => c.Name == "InventoryButton" || c.Name == "InventoryButton") is TextureControl inventoryButton)
		if (dynamic_cast<TextureControl*>(getControls()->FirstOrDefault([&] (std::any c)
		{
			return c->Name == L"InventoryButton" || c->Name == L"InventoryButton";
		})) != nullptr inventoryButton)
		{
			inventoryButton->Interactive = true;
			inventoryButton::BringToFront();
			inventoryButton::Click += [&] (_, _)
			{
				getScene() == nullptr ? nullptr : getScene()->SetMouseInputConsumed();
				auto inventory = (dynamic_cast<GameScene*>(getScene())) == nullptr ? nullptr : (dynamic_cast<GameScene*>(getScene()))->getInventoryControl();
				if (inventory == nullptr)
				{
					return;
				}
    
				if (inventory->getVisible())
				{
					inventory->Hide();
				}
				else
				{
					inventory->Show();
				}
    
				SoundController::getInstance() == nullptr ? nullptr : SoundController::getInstance()->PlayBuffer(L"Sound/iButtonClick.wav");
			};
		}

//C# TO C++ CONVERTER TODO TASK: C++ has no equivalent to C# pattern variables in 'is' expressions:
//ORIGINAL LINE: if (Controls.FirstOrDefault(c => c.Name == "SettingsButton") is TextureControl settingsButton)
		if (dynamic_cast<TextureControl*>(getControls()->FirstOrDefault([&] (std::any c)
		{
			return c->Name == L"SettingsButton";
		})) != nullptr settingsButton)
		{
			settingsButton->Interactive = true;
			settingsButton::BringToFront();
			settingsButton::Click += [&] (_, _)
			{
				getScene() == nullptr ? nullptr : getScene()->SetMouseInputConsumed();
				auto pauseMenu = (dynamic_cast<GameScene*>(getScene())) == nullptr ? nullptr : (dynamic_cast<GameScene*>(getScene()))->getPauseMenu();
				if (pauseMenu == nullptr)
				{
					return;
				}
    
				bool show = !pauseMenu->getVisible();
				pauseMenu->setVisible(show);
				if (show)
				{
					pauseMenu->BringToFront();
					if (getScene() != nullptr)
					{
						getScene()->setFocusControl(pauseMenu);
					}
				}
				else if (getScene() == nullptr ? nullptr : getScene()->getFocusControl() == pauseMenu)
				{
					getScene()->setFocusControl(nullptr);
				}
    
				SoundController::getInstance() == nullptr ? nullptr : SoundController::getInstance()->PlayBuffer(L"Sound/iButtonClick.wav");
			};
		}
		}

	void MainControl::Update(GameTime *gameTime)
	{
		_hoveredHudElements = 0;
		DynamicLayoutControl::Update(gameTime);

		if (_hoveredHudElements > 0)
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
