#include "KeyboardAndroid.h"

using namespace Android::App;
using namespace Android::Content;
using namespace Android::Views::InputMethods;
using namespace Client::Main;
using namespace Microsoft::Xna::Framework::Input;

namespace MuAndroid
{

	wchar_t TextInputEventArgs::getCharacter() const
	{
		return Character;
	}

	Keys *TextInputEventArgs::getKey() const
	{
		return Key;
	}

	TextInputEventArgs::TextInputEventArgs(wchar_t character, Keys *key)
	{
		Character = character;
		Key = key;
	}

Activity *AndroidKeyboard::Activity;

	Activity *AndroidKeyboard::getActivity()
	{
		return Activity;
	}

	void AndroidKeyboard::setActivity(Activity *value)
	{
		Activity = value;
	}

	void AndroidKeyboard::Show()
	{
		if (getActivity() == nullptr)
		{
			return;
		}

		// Keyboard methods must be called on the Android UI thread
		getActivity()->RunOnUiThread([&] ()
		{
			auto imm = dynamic_cast<InputMethodManager*>(getActivity()->GetSystemService(Context->InputMethodService));
			auto view = ((getActivity()->CurrentFocus) != nullptr) ? getActivity()->CurrentFocus : getActivity()->Window == nullptr ? nullptr : getActivity()->Window.DecorView;
    
			if (imm != nullptr && view != nullptr)
			{
				// FIX: Force view to accept focus in touch mode
				// Sometimes MonoGame's SurfaceView doesn't want to accept focus in touch mode by default,
				// which causes RequestFocus() to fail and keyboard to show/hide immediately.
				view.Focusable = true;
				view.FocusableInTouchMode = true;
    
				// Request focus to ensure the view can accept keyboard input
				view.RequestFocus();
				// Use Forced flag to ensure keyboard shows even if system thinks otherwise
				imm->ShowSoftInput(view, ShowFlags::Forced);
			}
		});
	}

	void AndroidKeyboard::Hide()
	{
		if (getActivity() == nullptr)
		{
			return;
		}

		// Keyboard methods must be called on the Android UI thread
		getActivity()->RunOnUiThread([&] ()
		{
			auto imm = dynamic_cast<InputMethodManager*>(getActivity()->GetSystemService(Context->InputMethodService));
			auto view = ((getActivity()->CurrentFocus) != nullptr) ? getActivity()->CurrentFocus : getActivity()->Window == nullptr ? nullptr : getActivity()->Window.DecorView;
    
			if (imm != nullptr && view != nullptr)
			{
				imm->HideSoftInputFromWindow(view.WindowToken, HideSoftInputFlags::None);
			}
		});
	}

	void AndroidKeyboard::RaiseTextInput(wchar_t character, Keys *key)
	{
		auto args = new TextInputEventArgs(character, key);

		// Android activity callbacks run on the UI thread; marshal to the game thread
		// before touching game/UI state to avoid races with the update/draw loop.
		if (MuGame::getInstance() == nullptr)
		{
			TextInput +== nullptr ? nullptr : TextInput::Invoke(nullptr, args);

//C# TO C++ CONVERTER TODO TASK: A 'delete args' statement was not added since args was passed to a method or constructor. Handle memory management manually.
			return;
		}

		MuGame::ScheduleOnMainThread([&] ()
		{
//C# TO C++ CONVERTER TODO TASK: A 'delete args' statement was not added since args was passed to a method or constructor. Handle memory management manually.
			return TextInput == nullptr ? nullptr : TextInput::Invoke(nullptr, args);
		});

//C# TO C++ CONVERTER TODO TASK: A 'delete args' statement was not added since args was passed to a method or constructor. Handle memory management manually.
	}
}
