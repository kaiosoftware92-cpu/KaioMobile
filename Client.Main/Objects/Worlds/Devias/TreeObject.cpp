#include "TreeObject.h"

using namespace Client::Main::Content;

namespace Client::Main::Objects::Worlds::Devias
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *TreeObject::Load()
	{
		auto idx = std::to_wstring(getType() + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object3/Object{0}.bmd", idx)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}
}
