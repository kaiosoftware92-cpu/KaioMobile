#include "Warp01NPCObject.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS::Effects
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Warp01NPCObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"NPC/warp01.bmd")));
		setBlendState(getBlendState()->Additive);
		Vector3 tempVar(0.5f, 0.5f, 0.5f);
		setLight(&tempVar);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void Warp01NPCObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
	}
}
