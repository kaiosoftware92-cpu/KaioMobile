#include "LogoSunObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Logo
{

	LogoSunObject::LogoSunObject()
	{
		setLightEnabled(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *LogoSunObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Logo/Logo04.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
		setBlendState(getBlendState()->Additive);
	}
}
