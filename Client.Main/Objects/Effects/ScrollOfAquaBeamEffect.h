#pragma once

#include "../EffectObject.h"
#include <string>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WalkerObject; }

#nullable enable
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Scroll of Aqua Beam visual effect (Skill ID 12).
	/// Based on original MU client BITMAP_BOSS_LASER rendering.
	/// </summary>
	class ScrollOfAquaBeamEffect final : public EffectObject
	{
	private:
		static const std::wstring BeamTexturePath; // BITMAP_SPARK + 1
		static const std::wstring SoundAquaBeam;

		static constexpr int BeamSegments = 20;
		static constexpr float SegmentStep = 50.0f;
		static constexpr float BeamScale = 64.0f;
		static constexpr float BeamLifeFrames = 20.0f;

		static Vector3 *const SpawnOffset;

		WalkerObject *const _caster;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly System.Nullable<Vector3> _targetPosition;
		std::optional<Vector3*> _targetPosition;

		Vector3 *_startPosition;
		Vector3 *_directionStep;
		float _lifeFrames = BeamLifeFrames;
		float _time = 0;
		bool _initialized = false;
		bool _soundPlayed = false;

		SpriteBatch *_spriteBatch = nullptr!;
		Texture2D *_beamTexture = nullptr!;

		DynamicLight *const _beamLight;
		bool _lightAdded = false;

	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfAquaBeamEffect(WalkerObject caster, System.Nullable<Vector3> targetPosition = null)
		ScrollOfAquaBeamEffect(WalkerObject *caster, std::optional<Vector3*> &targetPosition = std::nullopt);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		void InitializeBeam();

		Vector3 *GetForwardDirection(Vector3 *casterPos);

		void UpdateDynamicLight();

		void DrawBeam();

		void DrawSprite(Texture2D *texture, Vector3 *worldPos, Color *color, float rotation, float scale);

		static float ComputeScreenScale(Vector3 *worldPos, float baseScale);

		void RemoveSelf();

	public:
		virtual ~ScrollOfAquaBeamEffect();
	};
}
