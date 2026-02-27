#include "GreatDrakan.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::Monsters
{

	GreatDrakan::GreatDrakan()
	{
		setScale(1.0f);
		// Set meshes that should NOT use blending (equivalent to NoneBlendMesh = true)
		getNoneBlendMeshes().insert(0); // Mesh 0: no blending
		getNoneBlendMeshes().insert(3); // Mesh 3: no blending
		getNoneBlendMeshes().insert(4); // Mesh 4: no blending
		// Mesh 1 and 2 will use blending (not in NoneBlendMeshes set)
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *GreatDrakan::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster55.bmd"))); // TODO
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
	}
}
