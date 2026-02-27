#include "AndroidTextFieldControl.h"
#include "KeyboardAndroid.h"

using namespace Client::Main::Controls::UI;
using namespace Microsoft::CodeAnalysis;
using namespace Microsoft::Xna::Framework::Input;

namespace MuAndroid
{

	void AndroidTextFieldControl::OnFocus()
	{
		TextFieldControl::OnFocus();

		Task::Run(async[&] ()
		{
			auto result = await KeyboardInput::Show(title: getLabel(), description: getPlaceholder(), defaultText: getValue(), usePasswordMode: getMaskValue());
    
			if (result != nullptr)
			{
				setValue(result);
			}
		})->ConfigureAwait(false);


		//// Subscribe to Android text input event (Critical for soft keyboard and scrcpy)
		//AndroidKeyboard.TextInput += OnTextInput;
		//AndroidKeyboard.Show();
	}

	void AndroidTextFieldControl::OnBlur()
	{
		TextFieldControl::OnBlur();

		//AndroidKeyboard.TextInput -= OnTextInput;
		//AndroidKeyboard.Hide();
	}

	void AndroidTextFieldControl::OnTextInput(std::any sender, TextInputEventArgs *e)
	{
		bool textChanged = false;

		// Handle control keys by character or key code
		if (e->getCharacter() == L'\r' || e->getKey() == Keys->Enter)
		{
			OnEnterKeyPressed();
			OnValueChanged();
			return; // Enter usually consumes the event
		}
		else if (e->getCharacter() == L'\b' || e->getKey() == Keys->Back)
		{
			// Backspace - delete last character
			if (_inputText->length() > 0)
			{
				_inputText->remove(_inputText->length() - 1, 1);
				textChanged = true;
			}
		}
		else if (e->getCharacter() != L'\0' && !std::iscntrl(e->getCharacter()))
		{
			// Standard printable character input
			_inputText->append(e->getCharacter());
			textChanged = true;
		}

		if (textChanged)
		{
			UpdateScrollOffset();
			MoveCursorToEnd();
			OnValueChanged();
		}
	}
}
