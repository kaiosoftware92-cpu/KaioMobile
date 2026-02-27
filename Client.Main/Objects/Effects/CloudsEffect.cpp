#include "CloudsEffect.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring CloudsEffect::getTexturePath() const
	{
		return std::wstring::Format(L"Effect/clouds.jpg");
	}

	CloudsEffect::CloudsEffect()
	{
		setBlendState(getBlendState()->Additive);
		setLightEnabled(true);
		setLight(Vector3::One);
	}

	void CloudsEffect::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);
	}
}
