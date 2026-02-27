#include "TargetPosition1.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring TargetPosition1::getTexturePath() const
	{
		return std::wstring::Format(L"Effect/cursorpin02.jpg");
	}

	TargetPosition1::TargetPosition1()
	{
		setBlendState(getBlendState()->Additive);
		setLightEnabled(true);
		setLight(Vector3::One);
		setDepthState(DepthStencilState::DepthRead);
	}

	void TargetPosition1::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);
	}
}
