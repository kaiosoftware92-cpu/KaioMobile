#include "TwistingSlashWeaponShadow.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	TwistingSlashWeaponShadow::TwistingSlashWeaponShadow()
	{
		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->AlphaBlend);
		setBlendMeshState(getBlendState()->AlphaBlend);
		setBlendMesh(-2);
		setBlendMeshLight(0.35f);
		setAlpha(0.35f);
		setLightEnabled(false);
		Vector3 tempVar(0.35f, 0.3f, 0.25f);
		setLight(&tempVar);
		setRenderShadow(false);
		setUseSunLight(false);
		setDepthState(DepthStencilState::DepthRead);
	}
}
