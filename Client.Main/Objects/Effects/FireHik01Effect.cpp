#include "FireHik01Effect.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring FireHik01Effect::getTexturePath() const
	{
		return std::wstring::Format(L"Effect/firehik01.jpg");
	}

	FireHik01Effect::FireHik01Effect()
	{
		setBlendState(getBlendState()->Additive);
		setLightEnabled(true);
		setLight(Vector3::One);
		setIsTransparent(true);
		DepthStencilState tempVar();
		setDepthState(&tempVar);
		getDepthState()->DepthBufferEnable = true;
		getDepthState()->DepthBufferWriteEnable = false;
	}
}
