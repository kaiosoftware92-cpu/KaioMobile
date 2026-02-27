#include "FlareEffect.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring FlareEffect::getTexturePath() const
	{
		return L"Effect/flare.jpg";
	}

	FlareEffect::FlareEffect()
	{
		setBlendState(getBlendState()->Additive);
		setLightEnabled(true);
		Vector3 tempVar(0.7f, 0.7f, 0.7f);
		setLight(&tempVar);
	}

	void FlareEffect::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);

		auto lumi = (MathF::Sin(static_cast<float>(gameTime->TotalGameTime.TotalMilliseconds) * 0.039f) + 1) * 0.2f + 0.6f;
		Vector3 tempVar(lumi * 0.7f, lumi * 0.7f, lumi * 0.7f);
		setLight(&tempVar);
	}
}
