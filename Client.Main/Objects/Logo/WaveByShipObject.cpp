#include "WaveByShipObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Logo
{

	WaveByShipObject::WaveByShipObject()
	{
		setLightEnabled(true);
		setBlendState(getBlendState()->Additive);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *WaveByShipObject::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Logo/Logo02.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::LoadContent();
	}
}
