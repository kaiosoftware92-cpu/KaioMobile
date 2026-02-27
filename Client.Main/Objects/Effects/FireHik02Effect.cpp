#include "FireHik02Effect.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring FireHik02Effect::getTexturePath() const
	{
		return std::wstring::Format(L"Effect/firehik02.jpg");
	}

	FireHik02Effect::FireHik02Effect()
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
