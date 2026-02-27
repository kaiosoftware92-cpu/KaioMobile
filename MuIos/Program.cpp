#include "Program.h"
#include "../Client.Main/MuGame.h"

using namespace Foundation;
using namespace UIKit;

namespace MuIos
{

Client::Main::MuGame *Program::game;

	void Program::RunGame()
	{
		game = new Client::Main::MuGame();
		game->Run();
	}

	void Program::Main(std::vector<std::wstring> &args)
	{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		UIApplication::Main(args, nullptr, typeof(Program));
	}

	void Program::FinishedLaunching(UIApplication *app)
	{
		RunGame();
	}
}
