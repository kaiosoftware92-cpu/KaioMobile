#include "MuLogo.h"
#include "../TextureControl.h"

using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Login
{

	MuLogo::MuLogo()
	{
		TextureControl *tempVar = new TextureControl();
		tempVar->setTexturePath(L"Logo/MU-logo.tga");
		tempVar->setBlendState(Blendings::Alpha);
		tempVar->setScale(1.0f);
		getControls()->Add(tempVar);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was passed to a method or constructor. Handle memory management manually.
	}
}
