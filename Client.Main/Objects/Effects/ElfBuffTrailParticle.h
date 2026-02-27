#pragma once

#include "../SpriteObject.h"
#include <string>

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Trail particle that stays in place and fades out.
	/// Creates a smooth, organic particle trail behind orbiting lights.
	/// </summary>
	class ElfBuffTrailParticle : public SpriteObject
	{
	private:
		const float _lifetime;
		const float _initialScale;
		const float _initialAlpha;
		Vector3 *const _drift;
		float _age = 0;

	public:
		virtual ~ElfBuffTrailParticle()
		{
			delete _drift;
		}

		std::wstring getTexturePath() const override;

		ElfBuffTrailParticle(Vector3 *position, float hueShift, float sizeMultiplier = 1.0f);

		void Update(GameTime *gameTime) override;

	private:
		void Despawn();
	};
}
