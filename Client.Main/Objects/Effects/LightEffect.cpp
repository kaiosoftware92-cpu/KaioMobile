#include "LightEffect.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring LightEffect::getTexturePath() const
	{
		return std::wstring::Format(L"Effect/flare01.jpg");
	}

	LightEffect::LightEffect()
	{
		setBlendState(getBlendState()->Additive);
		setLightEnabled(true);
		setLight(Vector3::One);
		setDepthState(DepthStencilState::DepthRead);
	}

	void LightEffect::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);
	}
}
