#pragma once

#include "BaseScene.h"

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
	class TestScene : public BaseScene
	{
	private:
		LoginDialog *_loginDialog;

	public:
		virtual ~TestScene()
		{
			delete _loginDialog;
		}

		TestScene();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
