#include "Lightning2Effect.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring Lightning2Effect::getTexturePath() const
	{
		return std::wstring::Format(L"Effect/lightning2.jpg");
	}

	Lightning2Effect::Lightning2Effect()
	{
		setBlendState(getBlendState()->Additive);
		setLightEnabled(true);
		setLight(Vector3::One);
	}

	void Lightning2Effect::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);
	}
}
