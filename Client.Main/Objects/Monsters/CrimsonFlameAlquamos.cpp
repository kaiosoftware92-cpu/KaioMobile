#include "CrimsonFlameAlquamos.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	CrimsonFlameAlquamos::CrimsonFlameAlquamos()
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *CrimsonFlameAlquamos::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster365.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}

	void CrimsonFlameAlquamos::Update(GameTime *gameTime)
	{
		MonsterObject::Update(gameTime);
		setBlendMesh(-2);
	}
}
