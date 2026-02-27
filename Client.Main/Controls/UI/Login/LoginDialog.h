#pragma once

#include "../PopupFieldDialog.h"
#include <string>
#include <iostream>
#include <any>
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class TextureControl; }
namespace Client::Main::Controls::UI { class TextFieldControl; }
namespace Client::Main::Controls::UI { class LabelControl; }
namespace Client::Main::Controls::UI { class OkButton; }

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Login
{
	class LoginDialog : public PopupFieldDialog
	{
		// Fields
	private:
		TextureControl *const _line1;
		TextureControl *const _line2;
		TextFieldControl *const _userInput;
		LabelControl *const _serverNameLabel;
		TextFieldControl *const _passwordInput;
		OkButton *const _okButton;

		// Properties
	public:
		virtual ~LoginDialog()
		{
			delete _line1;
			delete _line2;
			delete _userInput;
			delete _serverNameLabel;
			delete _passwordInput;
			delete _okButton;
		}

		std::wstring getServerName() const;
		void setServerName(const std::wstring &value);

		/// <summary>
		/// Gets the username entered in the text field.
		/// </summary>
		std::wstring getUsername() const;

		/// <summary>
		/// Gets the password entered in the text field.
		/// </summary>
		std::wstring getPassword() const;

		// Events
		/// <summary>
		/// Invoked when the user confirms login (clicks OK or presses Enter in the password field).
		/// </summary>
		TangibleEvent<EventHandler> *LoginAttempt = new TangibleEvent<EventHandler>();

		// Constructors
		LoginDialog();

		// Public Methods
		/// <summary>
		/// Sets focus on the username field (called from the scene).
		/// </summary>
		void FocusUsername();

		void Update(GameTime *gameTime) override;

		// Protected Methods
	protected:
		void OnScreenSizeChanged() override;

		// Private Methods
		// Method called after clicking the OK button
	private:
		void OkButton_Click(std::any sender, EventArgs *e);

		// Method called after pressing Enter in the password field
		void PasswordInput_EnterPressed(std::any sender, EventArgs *e);

		// Invokes the LoginAttempt event
		void AttemptLogin();
	};
}
