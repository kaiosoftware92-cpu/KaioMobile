#include "HouseObject.h"
#include "../../../MuGame.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Graphics::PackedVector;

namespace Client::Main::Objects::Worlds::Lorencia
{

	HouseObject::HouseObject()
	{
		setLightEnabled(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *HouseObject::Load()
	{
		auto idx = std::to_wstring(getType() - static_cast<unsigned short>(ModelType::House01) + 1)->PadLeft(2, L'0');

		if (idx == L"03")
		{
			setBlendMesh(4);
			setBlendMeshState(getBlendState()->Additive);
		}
		else if (idx == L"04")
		{
			setBlendMesh(8);
			setBlendMeshState(getBlendState()->Additive);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object1/House{0}.bmd", idx)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void HouseObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		_alphaTarget = (MuGame::getRandom()->Next() % 4 + 6) * 0.1f;
		_alpha = MathHelper::Lerp(_alpha, _alphaTarget, 0.1f);
		setBlendMeshLight(_alpha);
	}

	void HouseObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
