//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "CharacterDeletionDialog.h"
#include "../LabelControl.h"

using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::SelectCharacter
{

Color *const CharacterDeletionDialog::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const CharacterDeletionDialog::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const CharacterDeletionDialog::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const CharacterDeletionDialog::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const CharacterDeletionDialog::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const CharacterDeletionDialog::Theme::Accent = new Color(212, 175, 85);
Color *const CharacterDeletionDialog::Theme::AccentBright = new Color(255, 215, 120);
Color *const CharacterDeletionDialog::Theme::AccentDim = new Color(140, 115, 55);
Color *const CharacterDeletionDialog::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const CharacterDeletionDialog::Theme::Secondary = new Color(90, 140, 200);
Color *const CharacterDeletionDialog::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const CharacterDeletionDialog::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const CharacterDeletionDialog::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const CharacterDeletionDialog::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const CharacterDeletionDialog::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const CharacterDeletionDialog::Theme::TextWhite = new Color(240, 240, 245);
Color *const CharacterDeletionDialog::Theme::TextGold = new Color(255, 220, 130);
Color *const CharacterDeletionDialog::Theme::TextGray = new Color(160, 165, 175);
Color *const CharacterDeletionDialog::Theme::TextDark = new Color(100, 105, 115);
Color *const CharacterDeletionDialog::Theme::Success = new Color(80, 200, 120);
Color *const CharacterDeletionDialog::Theme::Warning = new Color(240, 180, 60);
Color *const CharacterDeletionDialog::Theme::Danger = new Color(220, 80, 80);

	CharacterDeletionDialog::CharacterDeletionDialog(const std::wstring &characterName) : _characterName(characterName)
	{

		setAutoViewSize(false);
		Point tempVar(550, 400);
		setViewSize(&tempVar);
		setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter);
		setInteractive(true);

		InitializeControls();

		// Ensure dialog appears on top of character cards
		BringToFront();
	}

	void CharacterDeletionDialog::InitializeControls()
	{
		// Title
		_titleLabel = new LabelControl();
		_titleLabel->setText(L"DELETE CHARACTER");
		_titleLabel->setFontSize(20.0f);
		_titleLabel->setTextColor(Theme::Danger);
		_titleLabel->setAlign(ControlAlign::Top | ControlAlign::HorizontalCenter);
		_titleLabel->setMargin(Margin());
		_titleLabel->getMargin().Top = 10;
		getControls()->Add(_titleLabel);

		// Warning message
		_messageLabel = new LabelControl();
		_messageLabel->setText(StringHelper::formatSimple(L"Are you sure you want to delete '{0}'?\n\nThis action cannot be undone!\n\nEnter your security code to confirm:", _characterName));
		_messageLabel->setFontSize(13.0f);
		_messageLabel->setTextColor(Theme::TextWhite);
		_messageLabel->setAlign(ControlAlign::Top | ControlAlign::HorizontalCenter);
		_messageLabel->setMargin(Margin());
		_messageLabel->getMargin().Top = 70;
		Point tempVar(450, 120);
		_messageLabel->setViewSize(&tempVar);
		_messageLabel->setX(50);
		getControls()->Add(_messageLabel);

		// Security code label
		_securityCodeLabel = new LabelControl();
		_securityCodeLabel->setText(L"Security Code:");
		_securityCodeLabel->setFontSize(13.0f);
		_securityCodeLabel->setTextColor(Theme::TextWhite);
		_securityCodeLabel->setX(50);
		_securityCodeLabel->setY(200);
		getControls()->Add(_securityCodeLabel);

		// Security code input
		_securityCodeInput = new TextBoxControl();
		_securityCodeInput->setX(50);
		_securityCodeInput->setY(230);
		Point tempVar2(450, 36);
		_securityCodeInput->setViewSize(&tempVar2);
		_securityCodeInput->setMaxLength(20);
		_securityCodeInput->setPlaceholderText(L"Enter security code...");
		_securityCodeInput->setFontSize(8.0f);
		_securityCodeInput->setBackgroundColor(Theme::BgDark);
		_securityCodeInput->setTextColor(Theme::TextWhite);
		_securityCodeInput->setBorderColor(Theme::BorderInner);
		_securityCodeInput->setBorderThickness(1);
		getControls()->Add(_securityCodeInput);
		_securityCodeInput->Focus();

		// Delete button
		_confirmButton = CreateModernButton(L"DELETE CHARACTER", Theme::Danger);
		_confirmButton->setX(50);
		_confirmButton->setY(300);
		Point tempVar3(220, 40);
		_confirmButton->setViewSize(&tempVar3);
		_confirmButton->Click->addListener(L"OnConfirmClick", [&] (std::any sender, System::EventArgs e) {OnConfirmClick(sender, e);});
		getControls()->Add(_confirmButton);

		// Cancel button
		_cancelButton = CreateModernButton(L"CANCEL", Theme::BgLight);
		_cancelButton->setX(280);
		_cancelButton->setY(300);
		Point tempVar4(220, 40);
		_cancelButton->setViewSize(&tempVar4);
		_cancelButton->Click->addListener(L"OnCancelClick", [&] (std::any sender, System::EventArgs e) {OnCancelClick(sender, e);});
		getControls()->Add(_cancelButton);
	}

	ButtonControl *CharacterDeletionDialog::CreateModernButton(const std::wstring &text, Color *baseColor)
	{
		ButtonControl *tempVar = new ButtonControl();
		tempVar->setText(text);
		tempVar->setFontSize(13.0f);
		tempVar->setAutoViewSize(false);
		tempVar->setBackgroundColor(baseColor);
		tempVar->setHoverBackgroundColor(Color::Lerp(baseColor, Color::White, 0.2f));

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
