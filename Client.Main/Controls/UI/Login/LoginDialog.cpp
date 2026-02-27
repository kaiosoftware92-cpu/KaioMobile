//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "LoginDialog.h"
#include "../TextureControl.h"
#include "../TextFieldControl.h"
#include "../LabelControl.h"
#include "../OkButton.h"
#include "../../../MuGame.h"

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Login
{

	std::wstring LoginDialog::getServerName() const
	{
		return _serverNameLabel->getText();
	}

	void LoginDialog::setServerName(const std::wstring &value)
	{
		_serverNameLabel->setText(value);
	}

	std::wstring LoginDialog::getUsername() const
	{
		return _userInput->getValue();
	}

	std::wstring LoginDialog::getPassword() const
	{
		return _passwordInput->getValue();
	}

	LoginDialog::LoginDialog() : _userInput(TextFieldControl::Create()), _passwordInput(TextFieldControl::Create()), _okButton(new OkButton();
		_okButton->setY(160);
		_okButton->setAlign(ControlAlign::HorizontalCenter))
		{
		Point tempVar(300, 200);
		setControlSize(&tempVar);

		LabelControl *tempVar2 = new LabelControl();
		tempVar2->setText(L"MU Online");
		tempVar2->setAlign(ControlAlign::HorizontalCenter);
		tempVar2->setY(15);
		tempVar2->setFontSize(12);
		getControls()->Add(tempVar2);

		TextureControl *tempVar3 = new TextureControl();
		tempVar3->setTexturePath(L"Interface/GFx/popup_line_m.ozd");
		tempVar3->setX(10);
		tempVar3->setY(40);
		tempVar3->setAutoViewSize(false);
		getControls()->Add(_line1 = tempVar3);

		LabelControl *tempVar4 = new LabelControl();
		tempVar4->setText(L"OpenMU Server 1");
		tempVar4->setAlign(ControlAlign::HorizontalCenter);
		tempVar4->setY(55);
		tempVar4->setFontSize(12);
		Color tempVar5(241, 188, 37);
		tempVar4->setTextColor(&tempVar5);
		getControls()->Add(_serverNameLabel = tempVar4);

		LabelControl *tempVar6 = new LabelControl();
		tempVar6->setText(L"User");
		tempVar6->setY(90);
		tempVar6->setX(20);
		tempVar6->setAutoViewSize(false);
		Point tempVar7(70, 20);
		tempVar6->setViewSize(&tempVar7);
		tempVar6->setTextAlign(HorizontalAlign::Right);
		tempVar6->setFontSize(12.0f);
		getControls()->Add(tempVar6);

		LabelControl *tempVar8 = new LabelControl();
		tempVar8->setText(L"Password");
		tempVar8->setY(120);
		tempVar8->setX(20);
		tempVar8->setAutoViewSize(false);
		Point tempVar9(70, 20);
		tempVar8->setViewSize(&tempVar9);
		tempVar8->setTextAlign(HorizontalAlign::Right);
		tempVar8->setFontSize(12.0f);
		getControls()->Add(tempVar8);

		TextureControl *tempVar10 = new TextureControl();
		tempVar10->setTexturePath(L"Interface/GFx/popup_line_m.ozd");
		tempVar10->setX(10);
		tempVar10->setY(150);
		tempVar10->setAutoViewSize(false);
		tempVar10->setAlpha(0.7f);
		getControls()->Add(_line2 = tempVar10);

		_userInput->setX(100);
		_userInput->setY(87);
		_userInput->setSkin(TextFieldSkin::NineSlice);

		_passwordInput->setX(100);
		_passwordInput->setY(117);
		_passwordInput->setMaskValue(true);
		_passwordInput->setSkin(TextFieldSkin::NineSlice);

		_passwordInput->ValueChanged->addListener(L"PasswordInput_EnterPressed", [&] (std::any sender, System::EventArgs e) {PasswordInput_EnterPressed(sender, e);}); // Use dedicated method
		getControls()->Add(_userInput);
		getControls()->Add(_passwordInput);

		_userInput->Click->addListener([&] (s, e)
		{
			_userInput->OnFocus();
			_passwordInput->OnBlur();
		});
		_passwordInput->Click->addListener([&] (s, e)
		{
			_passwordInput->OnFocus();
			_userInput->OnBlur();
		});

		_okButton->Click->addListener(L"OkButton_Click", [&] (std::any sender, System::EventArgs e) {OkButton_Click(sender, e);}); // Use dedicated method
		getControls()->Add(_okButton);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar10' statement was not added since tempVar10 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar8' statement was not added since tempVar8 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar6' statement was not added since tempVar6 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar4' statement was not added since tempVar4 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar3' statement was not added since tempVar3 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was passed to a method or constructor. Handle memory management manually.
		}

	void LoginDialog::FocusUsername()
	{
		MuGame::ScheduleOnMainThread([&] ()
		{
			_userInput == nullptr ? nullptr : _userInput->OnFocus();
			_passwordInput == nullptr ? nullptr : _passwordInput->OnBlur();
		}); // Ensure it's on the main thread
	}

	void LoginDialog::Update(GameTime *gameTime)
	{
		// Handle Tab key to switch focus between input fields
		if (MuGame::getInstance()->getKeyboard()->IsKeyDown(Keys->Tab) && MuGame::getInstance()->getPrevKeyboard()->IsKeyUp(Keys->Tab))
		{
			if (_userInput->getIsFocused())
			{
				_userInput->OnBlur();
				_passwordInput->OnFocus();
			}
			else if (_passwordInput->getIsFocused())
			{
				_passwordInput->OnBlur();
				_userInput->OnFocus();
			}
		}
		PopupFieldDialog::Update(gameTime);
	}

	void LoginDialog::OnScreenSizeChanged()
	{
		Point tempVar(getDisplaySize()->X - 20, 8);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
