#include "Spark03Effect.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring Spark03Effect::getTexturePath() const
	{
		return std::wstring::Format(L"Effect/Spark03.jpg");
	}

	Spark03Effect::Spark03Effect()
	{
		setBlendState(getBlendState()->Additive);
		setLightEnabled(true);
		Vector3 tempVar(0.5f, 0.5f, 0.5f);
		setLight(&tempVar);
		setScale(1.4f);
	}

	void Spark03Effect::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);
	}
}
