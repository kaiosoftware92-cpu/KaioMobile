#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include <any>
#include "exceptionhelper.h"
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main { class MuGame; }

using namespace Android;
using namespace Android::App;
using namespace Android::Content;
using namespace Android::Content::PM;
using namespace Android::OS;
using namespace Android::Provider;
using namespace Android::Util;
using namespace Android::Views;
using namespace Client::Data::Texture;
using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI;
namespace AndroidGameActivity = Microsoft::Xna::Framework::AndroidGameActivity;

namespace MuAndroid
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [Activity(Label = "@string/app_name", MainLauncher = true, Icon = "@mipmap/ic_launcher", AlwaysRetainTaskState = true, LaunchMode = LaunchMode.SingleInstance, ScreenOrientation = ScreenOrientation.Landscape, ConfigurationChanges = ConfigChanges.Orientation | ConfigChanges.Keyboard | ConfigChanges.KeyboardHidden | ConfigChanges.ScreenSize)] public class MainActivity : Microsoft.Xna.Framework.AndroidGameActivity
	class MainActivity : public AndroidGameActivity
	{
	private:
		static MainActivity *Instance;
		static int ScreenWidth;
		static int ScreenHeight;

		Client::Main::MuGame *_game;
		View *_view;

		/// <summary>
		/// Gets the current MainActivity instance.
		/// </summary>
	public:
		virtual ~MainActivity()
		{
			delete _game;
			delete _view;
		}

		static MainActivity *getInstance();
		static void setInstance(MainActivity *value);

		/// <summary>
		/// Actual screen width in pixels (set before game creation).
		/// </summary>
		static int getScreenWidth();
		static void setScreenWidth(int value);

		/// <summary>
		/// Actual screen height in pixels (set before game creation).
		/// </summary>
		static int getScreenHeight();
		static void setScreenHeight(int value);

	private:
		static constexpr int RequestWrite = 101;

		void RequestLegacyWritePermission();

		/// <summary>
		/// Gets the real screen size, accounting for navigation bars, notches, etc.
		/// </summary>
		void DetermineScreenSize();

		static std::wstring EnsureAndroidConfig();

		static std::wstring SaveCrashLog(const std::wstring &text);
		void ApplyAndroidDefaults();

	protected:
		void OnCreate(Bundle *bundle) override;

		/// <summary>
		/// Configures immersive fullscreen mode. Must be called after SetContentView.
		/// </summary>
	private:
		void HideSystemUI();

	public:
		void OnRequestPermissionsResult(int req, std::vector<std::wstring> &p, std::vector<Permission*> &res) override;

		/// <summary>
		/// Intercept key events from soft keyboard and forward to AndroidKeyboard.
		/// </summary>
		bool OnKeyDown(Keycode *keyCode, KeyEvent *e) override;

	private:
		static wchar_t GetCharacterFromKeyEvent(Keycode *keyCode, KeyEvent *e);

		Microsoft::Xna::Framework::Input::Keys *ConvertToMonoGameKeys(Keycode *keyCode);
	};
}
