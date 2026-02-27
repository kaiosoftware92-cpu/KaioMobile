#include "Flare01Effect.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring Flare01Effect::getTexturePath() const
	{
		return L"Effect/flare01.jpg";
	}

	Flare01Effect::Flare01Effect()
	{
		setBlendState(getBlendState()->Additive);
		setLightEnabled(true);
		Vector3 tempVar(1.0f, 0.2f, 0.0f);
		setLight(&tempVar);
	}
}
