#include "CloudLightEffect.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring CloudLightEffect::getTexturePath() const
	{
		return std::wstring::Format(L"Effect/cloudLight.jpg");
	}

	CloudLightEffect::CloudLightEffect()
	{
		setBlendState(getBlendState()->Additive);
		setLightEnabled(true);
		setLight(Vector3::One);
	}

	void CloudLightEffect::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);
	}
}
