#pragma once

#include "tangible_event.h"

using namespace Android::App;
using namespace Android::Content;
using namespace Android::Views::InputMethods;
using namespace Client::Main;
using namespace Microsoft::Xna::Framework::Input;

namespace MuAndroid
{
	/// <summary>
	/// Event args for text input on Android.
	/// </summary>
	class TextInputEventArgs : public EventArgs
	{
	private:
		wchar_t Character = L'\0';
		Keys *Key;

	public:
		wchar_t getCharacter() const;
		Keys *getKey() const;

		TextInputEventArgs(wchar_t character, Keys *key);
	};

	/// <summary>
	/// Helper for showing and hiding the Android soft keyboard.
	/// </summary>
	class AndroidKeyboard final
	{
	private:
		static Activity *Activity;

		/// <summary>
		/// Gets or sets the activity used to access the InputMethodManager.
		/// </summary>
	public:
		static Activity *getActivity();
		static void setActivity(Activity *value);

		/// <summary>
		/// Event fired when text is input on Android (from soft keyboard or physical keyboard).
		/// </summary>
		static TangibleEvent<EventHandler<TextInputEventArgs>> *TextInput = new TangibleEvent<EventHandler<TextInputEventArgs>>();

		/// <summary>
		/// Shows the soft keyboard.
		/// </summary>
		static void Show();

		/// <summary>
		/// Hides the soft keyboard.
		/// </summary>
		static void Hide();

		/// <summary>
		/// Raises TextInput event (called from MainActivity keyboard handler).
		/// </summary>
		static void RaiseTextInput(wchar_t character, Keys *key);
	};
}
