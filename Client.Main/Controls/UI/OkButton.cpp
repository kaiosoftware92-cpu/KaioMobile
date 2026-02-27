#include "OkButton.h"

using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI
{

	OkButton::OkButton()
	{
		setInteractive(true);
		setTileWidth(54);
		setTileHeight(30);
		Point tempVar(getTileWidth(), getTileHeight());
		setViewSize(&tempVar); // Ensure ViewSize is set from tile dimensions
		setTileY(0);
		setBlendState(Blendings::Alpha);
		setTexturePath(L"Interface/message_ok_b_all.tga");
	}

	void OkButton::Update(GameTime *gameTime)
	{
		SpriteControl::Update(gameTime);

		if (getIsMouseOver() && getIsMousePressed()) // check IsMousePressed from GameControl for click visual
		{
			setTileY(2);
		}
		else if (getIsMouseOver()) // hover state
		{
			setTileY(1);
		}
		else
		{
			setTileY(0);
		}
	}
}
