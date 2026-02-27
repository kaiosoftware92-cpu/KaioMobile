#pragma once

#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main { class MuGame; }

using namespace Foundation;
using namespace UIKit;

namespace MuIos
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [Register("AppDelegate")] class Program : UIApplicationDelegate
	class Program : public UIApplicationDelegate
	{
	private:
		static Client::Main::MuGame *game;

	public:
		static void RunGame();

		/// <summary>
		/// The main entry point for the application.
		/// </summary>
		static void Main(std::vector<std::wstring> &args);

		void FinishedLaunching(UIApplication *app) override;
	};
}
