#include "DeathBeamKnight.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters
{

	DeathBeamKnight::DeathBeamKnight()
	{
		setScale(1.9f);
		setBlendMesh(-2); // Makes the entire monster semi-transparent like in original
		setBlendMeshLight(1.0f);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *DeathBeamKnight::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster45.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}
}
