#include "EoTheCraftsmanPlaceObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Noria
{

	EoTheCraftsmanPlaceObject::EoTheCraftsmanPlaceObject()
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *EoTheCraftsmanPlaceObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Object4/Object19.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void EoTheCraftsmanPlaceObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
	}

	void EoTheCraftsmanPlaceObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}

	void EoTheCraftsmanPlaceObject::DrawMesh(int mesh)
	{
		if (mesh == 2)
		{
			setBlendState(getBlendState()->NonPremultiplied);
			setBlendMesh(1);
			setBlendMeshState(getBlendState()->Additive);
			setLightEnabled(true);
			setIsTransparent(true);
		}

		ModelObject::DrawMesh(mesh);

		setIsTransparent(false);
		setBlendMeshState(getBlendState()->Opaque);
		setBlendState(Blendings::Alpha);
		getGraphicsDevice()->DepthStencilState = DepthStencilState::Default;
	}
}
