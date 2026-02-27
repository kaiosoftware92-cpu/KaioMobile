#pragma once

#include "../SpriteObject.h"
#include <string>
#include <optional>

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Small glowing particle that drifts away from orbiting lights and fades out.
	/// Creates a magical sparkle trail effect.
	/// </summary>
	class ElfBuffSparkle : public SpriteObject
	{
	private:
		static ConcurrentBag<ElfBuffSparkle*> *const _pool;

		Vector3 *_velocity;
		float _lifetime = 0;
		float _initialScale = 0;
		float _rotationSpeed = 0;
		float _age = 0;

	public:
		virtual ~ElfBuffSparkle()
		{
			delete _velocity;
		}

		std::wstring getTexturePath() const override;

		ElfBuffSparkle(Vector3 *startPosition, float hueShift = 1.0f, float customLifetime = -1, std::optional<Vector3*> &customColor = std::nullopt);

		static ElfBuffSparkle *Rent(Vector3 *startPosition, float hueShift = 1.0f, float customLifetime = -1, std::optional<Vector3*> &customColor = std::nullopt);

	private:
		void Reset(Vector3 *startPosition, float hueShift, float customLifetime = -1, std::optional<Vector3*> &customColor = std::nullopt);

	public:
		void Update(GameTime *gameTime) override;

	private:
		void Recycle();
	};
}
