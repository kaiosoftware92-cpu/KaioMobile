#include "CarriageObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{

	CarriageObject::CarriageObject()
	{
		setLightEnabled(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *CarriageObject::Load()
	{
		auto idx = std::to_wstring(getType() - static_cast<unsigned short>(ModelType::Carriage01) + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object1/Carriage{0}.bmd", idx)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void CarriageObject::DrawMesh(int mesh)
	{
		if (mesh == 2)
		{
			setBlendState(Blendings::InverseDestinationBlend);
		}

		if (getType() == 101 && mesh == 1)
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
