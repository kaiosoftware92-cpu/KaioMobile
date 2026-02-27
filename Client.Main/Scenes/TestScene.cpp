#include "TestScene.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Login;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Effects;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Objects::Worlds::Lorencia;
using namespace Client::Main::Worlds;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Scenes
{

	TestScene::TestScene()
	{
		LoginDialog *tempVar = new LoginDialog();
		tempVar->setVisible(false);
		tempVar->setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter);
		getControls()->Add(_loginDialog = tempVar);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was passed to a method or constructor. Handle memory management manually.
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *TestScene::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ChangeWorldAsync<EmptyWorldControl*>();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await BaseScene::Load();

		_loginDialog->setVisible(true);
	}
}
