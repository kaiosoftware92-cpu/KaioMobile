//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "CharacterCreationDialog.h"
#include "../LabelControl.h"
#include "../MessageWindow.h"
#include "../../../MuGame.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Controls::UI::SelectCharacter
{

Color *const CharacterCreationDialog::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const CharacterCreationDialog::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const CharacterCreationDialog::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const CharacterCreationDialog::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const CharacterCreationDialog::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const CharacterCreationDialog::Theme::Accent = new Color(212, 175, 85);
Color *const CharacterCreationDialog::Theme::AccentBright = new Color(255, 215, 120);
Color *const CharacterCreationDialog::Theme::AccentDim = new Color(140, 115, 55);
Color *const CharacterCreationDialog::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const CharacterCreationDialog::Theme::Secondary = new Color(90, 140, 200);
Color *const CharacterCreationDialog::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const CharacterCreationDialog::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const CharacterCreationDialog::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const CharacterCreationDialog::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const CharacterCreationDialog::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const CharacterCreationDialog::Theme::TextWhite = new Color(240, 240, 245);
Color *const CharacterCreationDialog::Theme::TextGold = new Color(255, 220, 130);
Color *const CharacterCreationDialog::Theme::TextGray = new Color(160, 165, 175);
Color *const CharacterCreationDialog::Theme::TextDark = new Color(100, 105, 115);
Color *const CharacterCreationDialog::Theme::Success = new Color(80, 200, 120);
Color *const CharacterCreationDialog::Theme::Warning = new Color(240, 180, 60);
Color *const CharacterCreationDialog::Theme::Danger = new Color(220, 80, 80);

	CharacterCreationDialog::CharacterCreationDialog() : _availableClasses(CharacterClassInfo();
		tempVar.Class = CharacterClassNumber::DarkWizard;
		tempVar.Name = L"Dark Wizard";
		tempVar.Description = L"Masters of magical destruction.\nHigh magic damage, low defense.";
		CharacterClassInfo tempVar2 = CharacterClassInfo();
		tempVar2.Class = CharacterClassNumber::DarkKnight;
		tempVar2.Name = L"Dark Knight";
		tempVar2.Description = L"Warriors of strength and honor.\nHigh health and physical damage.";
		CharacterClassInfo tempVar3 = CharacterClassInfo();
		tempVar3.Class = CharacterClassNumber::FairyElf;
		tempVar3.Name = L"Fairy Elf";
		tempVar3.Description = L"Agile archers and healers.\nHigh agility, support abilities.";
		CharacterClassInfo tempVar4 = CharacterClassInfo();
		tempVar4.Class = CharacterClassNumber::MagicGladiator;
		tempVar4.Name = L"Magic Gladiator";
		tempVar4.Description = L"Hybrid warriors with magic.\nBalanced melee and magic skills.";
		CharacterClassInfo tempVar5 = CharacterClassInfo();
		tempVar5.Class = CharacterClassNumber::DarkLord;
		tempVar5.Name = L"Dark Lord";
		tempVar5.Description = L"Commanders with dark powers.\nSummons pets and commands armies.";
		CharacterClassInfo tempVar6 = CharacterClassInfo();
		tempVar6.Class = CharacterClassNumber::Summoner;
		tempVar6.Name = L"Summoner";
		tempVar6.Description = L"Mystics with curse powers.\nCurses enemies and summons.";
		CharacterClassInfo tempVar7 = CharacterClassInfo();
		tempVar7.Class = CharacterClassNumber::RageFighter;
		tempVar7.Name = L"Rage Fighter";
		tempVar7.Description = L"Hand-to-hand combat masters.\nHighest HP, powerful combos.";
		_availableClasses = std::vector<CharacterClassInfo> {tempVar, tempVar2, tempVar3, tempVar4, tempVar5, tempVar6, tempVar7})
		{

		setAutoViewSize(false);
		Point tempVar8(650, 550);
		setViewSize(&tempVar8);
		setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter);
		setInteractive(true);

		InitializeControls();
		UpdateClassDisplay();

		BringToFront();
		}

	void CharacterCreationDialog::InitializeControls()
	{
		// Title
		_titleLabel = new LabelControl();
		_titleLabel->setText(L"CREATE CHARACTER");
		_titleLabel->setFontSize(20.0f);
		_titleLabel->setTextColor(Theme::TextGold);
		_titleLabel->setAlign(ControlAlign::Top | ControlAlign::HorizontalCenter);
		_titleLabel->setMargin(Margin());
		_titleLabel->getMargin().Top = 10;
		getControls()->Add(_titleLabel);

		// Character name input label
		auto nameLabel = new LabelControl();
		nameLabel->setText(L"Character Name:");
		nameLabel->setFontSize(13.0f);
		nameLabel->setTextColor(Theme::TextWhite);
		nameLabel->setX(50);
		nameLabel->setY(75);
		getControls()->Add(nameLabel);

		// Character name input
		_nameInput = new TextBoxControl();
		_nameInput->setX(50);
		_nameInput->setY(100);
		Point tempVar(550, 36);
		_nameInput->setViewSize(&tempVar);
		_nameInput->setMaxLength(10);
		_nameInput->setPlaceholderText(L"Enter name (3-10 chars)...");
		_nameInput->setFontSize(8.0f);
		_nameInput->setBackgroundColor(Theme::BgDark);
		_nameInput->setTextColor(Theme::TextWhite);
		_nameInput->setBorderColor(Theme::BorderInner);
		_nameInput->setBorderThickness(1);
		getControls()->Add(_nameInput);

		// Class selection section
		auto classSectionLabel = new LabelControl();
		classSectionLabel->setText(L"Select Class:");

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
