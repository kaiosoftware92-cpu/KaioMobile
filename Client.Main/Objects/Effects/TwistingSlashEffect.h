#pragma once

#include "../EffectObject.h"
#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WalkerObject; }
namespace Client::Main::Objects::Effects { class SparkParticle; }
namespace Client::Main::Objects::Effects { class TwistingSlashWeaponShadow; }

#nullable enable
using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Twisting Slash visual effect: rotating slash arcs, sparks, and dynamic lighting.
	/// Inspired by original MU wheel skill visuals.
	/// </summary>
	class TwistingSlashEffect final : public EffectObject
	{
	private:
		static const std::wstring SlashTexturePath;
		static const std::wstring GlowTexturePath;
		static const std::wstring CoreTexturePath;
		static const std::wstring SparkTexturePath;

		static constexpr int MaxSparks = 80;
		static constexpr float SparkSpawnInterval = 0.008f;
		static constexpr int BurstSparkCount = 24;
		static constexpr float SparkScaleBoost = 1.9f;
		static constexpr float WeaponShadowInnerRadiusScale = 0.78f;
		static constexpr float WeaponShadowSpinSpeed = 18.0f;
		static constexpr float WeaponShadowBaseAlpha = 0.35f;
		static const float WeaponShadowTilt;

		WalkerObject *const _caster;
		const float _duration;
		float _remaining = 0;
		float _time = 0;
		float _spin = 0;
		float _sparkTimer = 0;

		Vector3 *_center;
		Vector3 *_orbitPosition;
		float _orbitRadius = 150.0f;
		float _orbitHeight = 55.0f;
		float _spinSpeed = 14.0f;

		SpriteBatch *_spriteBatch = nullptr!;
		Texture2D *_slashTexture = nullptr!;
		Texture2D *_glowTexture = nullptr!;
		Texture2D *_coreTexture = nullptr!;
		Texture2D *_sparkTexture = nullptr!;

		const std::vector<SparkParticle> _sparks = std::vector<SparkParticle>(MaxSparks);
		DynamicLight *const _centerLight;
		DynamicLight *const _orbitLight;
		bool _lightsAdded = false;
		bool _weaponShadowInitialized = false;

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private readonly TwistingSlashWeaponShadow? _weaponShadow;
		TwistingSlashWeaponShadow *const _weaponShadow;
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private readonly string? _weaponModelPath;
		const std::wstring _weaponModelPath;
		const int _weaponItemLevel;
		const bool _weaponExcellent;
		const bool _weaponAncient;

		Color *const _slashColor = new Color(1.0f, 0.62f, 0.32f, 1.0f);
		Color *const _glowColor = new Color(1.0f, 0.4f, 0.2f, 0.85f);
		Color *const _coreColor = new Color(1.0f, 0.85f, 0.45f, 1.0f);
		Color *const _sparkColor = new Color(1.0f, 0.85f, 0.25f, 1.0f);
		Color *const _sparkHotColor = new Color(1.0f, 0.25f, 0.05f, 1.0f);

	private:
		class SparkParticle
		{
		public:
			Vector3 *Position;
			Vector3 *Velocity;
			float Life = 0;
			float MaxLife = 0;
			float Rotation = 0;
			float Scale = 0;
			virtual ~SparkParticle()
			{
				delete Position;
				delete Velocity;
			}

		};

	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public TwistingSlashEffect(WalkerObject caster, float durationSeconds = 0.65f)
		TwistingSlashEffect(WalkerObject *caster, float durationSeconds = 0.65f);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		void DrawLayers(float lifeAlpha);

		void UpdateSparks(float dt);

		void SpawnSpark();

		void UpdateDynamicLights();

		void UpdateWeaponShadow(float orbitAngle);

		void DrawSprite(Texture2D *texture, Vector3 *worldPos, Color *color, float rotation, Vector2 *scale);

		static float ComputeScreenScale(Vector3 *worldPos, float baseScale);

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private static WeaponObject? GetWeaponSource(PlayerObject player)
		static WeaponObject *GetWeaponSource(PlayerObject *player);

		void RemoveSelf();

	public:
		virtual ~TwistingSlashEffect();
	};
}
