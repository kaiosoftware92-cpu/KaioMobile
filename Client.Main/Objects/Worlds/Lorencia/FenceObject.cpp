#include "FenceObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{

	FenceObject::FenceObject()
	{
		setLightEnabled(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *FenceObject::Load()
	{
		auto idx = std::to_wstring(getType() - static_cast<unsigned short>(ModelType::Fence01) + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object1/Fence{0}.bmd", idx)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void FenceObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
