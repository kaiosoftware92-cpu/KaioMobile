#include "ShipObject.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Graphics;

namespace Client::Main::Objects::Worlds::Login
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ShipObject::Load()
	{
		auto idx = std::to_wstring(getType() + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object95/Object{0}.bmd", idx)));
		Vector3 tempVar(getPosition()->X, getPosition()->Y, getPosition()->Z + 15.0f);
		setPosition(&tempVar);
		setIsTransparent(false);
		setLightEnabled(true);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void ShipObject::DrawMesh(int mesh)
	{
		if (mesh == 1 || mesh == 21)
		{
			setBlendState(getBlendState()->NonPremultiplied);
		}
		else if (mesh == 5 || mesh == 4)
		{
			setBlendState(getBlendState()->NonPremultiplied);
		}

		ModelObject::DrawMesh(mesh);

		setBlendState(Blendings::Alpha);
		getGraphicsDevice()->DepthStencilState = DepthStencilState::Default;
	}
}
