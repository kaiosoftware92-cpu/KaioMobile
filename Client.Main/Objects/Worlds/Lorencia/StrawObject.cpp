#include "StrawObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{

	StrawObject::StrawObject()
	{
		setLightEnabled(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *StrawObject::Load()
	{
		auto idx = std::to_wstring(getType() - static_cast<unsigned short>(ModelType::Straw01) + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object1/Straw{0}.bmd", idx)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void StrawObject::DrawMesh(int mesh)
	{
		if (getType() == 102)
		{
			BlendState tempVar();
			setBlendState(&tempVar);
			getBlendState()->ColorSourceBlend = Blend->One;
			getBlendState()->ColorDestinationBlend = Blend->Zero;
			getBlendState()->AlphaSourceBlend = Blend->One;
			getBlendState()->AlphaDestinationBlend = Blend->Zero;
			getBlendState()->ColorBlendFunction = BlendFunction->Add;
			getBlendState()->AlphaBlendFunction = BlendFunction->Add;

			getGraphicsDevice()->DepthStencilState = new DepthStencilState();
			getGraphicsDevice()->DepthStencilState->DepthBufferEnable = true;
			getGraphicsDevice()->DepthStencilState->DepthBufferWriteEnable = true;
			getGraphicsDevice()->DepthStencilState->DepthBufferFunction = CompareFunction::LessEqual;
		}

		ModelObject::DrawMesh(mesh);

		setBlendState(Blendings::Alpha);
		getGraphicsDevice()->DepthStencilState = DepthStencilState::Default;
	}
}
