#include "SeaWorm.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	SeaWorm::SeaWorm()
	{
		setRenderShadow(true);
		setScale(1.8f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *SeaWorm::Load()
	{
		// Model Loading Type: 38 -> File Number: 38 + 1 = 39
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster39.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// No specific PlaySpeed adjustments mentioned
	}
}
