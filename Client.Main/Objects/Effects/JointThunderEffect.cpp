#include "JointThunderEffect.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring JointThunderEffect::getTexturePath() const
	{
		return std::wstring::Format(L"Effect/JointThunder01.jpg");
	}

	JointThunderEffect::JointThunderEffect()
	{
		setBlendState(getBlendState()->Additive);
		setLightEnabled(true);
		setLight(Vector3::One);
	}

	void JointThunderEffect::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);
	}
}
