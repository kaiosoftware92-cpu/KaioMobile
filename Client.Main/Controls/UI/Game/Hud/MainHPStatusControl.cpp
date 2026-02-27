#include "MainHPStatusControl.h"

using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Hud
{

	MainHPStatusControl::MainHPStatusControl()
	{
		setTexturePath(L"Interface/GFx/main_I3.ozd");
		setScale(0.88f);
		setVertical(true);
		setInverse(true);
		setPercentage(0.75f);
		setBlendState(getBlendState()->AlphaBlend);
	}
}
