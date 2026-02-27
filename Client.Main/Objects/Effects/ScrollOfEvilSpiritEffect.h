#pragma once

#include "../EffectObject.h"
#include <string>
#include <vector>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WalkerObject; }
namespace Client::Main::Objects::Effects { class SpiritBolt; }
namespace Client::Main::Objects::Effects { class TailVertex; }

#nullable enable
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Scroll of Evil Spirit visual effect (Skill ID 9).
	/// Creates 4 spirit bolts at 90° intervals that spiral inward towards the caster.
	/// Renders as 3D cross-shaped ribbons (two perpendicular quads per segment).
	/// Based on original MU client: ZzzEffectJoint.cpp
	/// </summary>
	class ScrollOfEvilSpiritEffect final : public EffectObject
	{
	private:
		static const std::wstring JointSpiritTexturePath;
		static const std::wstring SoundEvil;

		// Original parameters from ZzzEffectJoint.cpp SubType 0
		static constexpr float InitialZOffset = 100.0f;
		static constexpr float TargetZOffset = 80.0f;
		static constexpr float Velocity = 40.0f;
		static constexpr float LifeTimeFrames = 49.0f;
		static constexpr int MaxTails = 6;
		static constexpr int SpiritCount = 4;
		static constexpr float HummingTurnRate = 10.0f;

		// Larger, more transparent spirits
		static constexpr float MainSpiritScale = 180.0f;
		static constexpr float VisualSpiritScale = 60.0f;
		static constexpr float AlphaMultiplier = 0.4f;

		// Dark light settings - shadows don't stack thanks to TerrainLightManager Min logic
		static constexpr float DarkLightRadius = 160.0f;
		static constexpr float DarkLightIntensity = 0.6f;

		// Subtractive blend state (RENDER_TYPE_ALPHA_BLEND_MINUS)
		static BlendState *const SubtractiveBlend;

		WalkerObject *const _caster;

		std::optional<Texture2D*> _spiritTexture;
		std::optional<BasicEffect*> _effect;

		const std::vector<SpiritBolt> _spirits = std::vector<SpiritBolt>(SpiritCount * 2);
		int _spiritCount = 0;

		// Dark lights for shadow effect (one per main spirit)
		const std::vector<DynamicLight*> _darkLights = std::vector<DynamicLight*>(SpiritCount);
		bool _lightsAdded = false;

		bool _soundPlayed = false;
		bool _initialized = false;

		// Vertex/index buffers for 3D rendering
		std::vector<VertexPositionColorTexture*> _vertices = nullptr!;
		std::vector<short> _indices = nullptr!;

	private:
		class SpiritBolt
		{
		public:
			Vector3 *Position;
			Vector3 *Angle; // Euler angles (Pitch, unused, Yaw) in degrees
			Vector3 *Direction; // Perturbation accumulator
			std::vector<TailVertex> Tails; // Each tail has 4 vertices (cross shape)
			int NumTails = 0;
			float LifeTime = 0;
			float Scale = 0;
			virtual ~SpiritBolt()
			{
				delete Position;
				delete Angle;
				delete Direction;
			}

		};

	private:
		class TailVertex
		{
		public:
			Vector3 *V0; // Left (-X)
			Vector3 *V1; // Right (+X)
			Vector3 *V2; // Down (-Z)
			Vector3 *V3; // Up (+Z)
			virtual ~TailVertex()
			{
				delete V0;
				delete V1;
				delete V2;
				delete V3;
			}

		};

	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfEvilSpiritEffect(WalkerObject caster, float targetAngle)
		ScrollOfEvilSpiritEffect(WalkerObject *caster, float targetAngle);

	private:
		void InitializeSpirits();

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

	private:
		void RemoveDarkLights();

	public:
		void Update(GameTime *gameTime) override;

		/// <summary>
		/// Creates tail vertices at current position forming a cross shape.
		/// Based on original CreateTail function in ZzzEffectJoint.cpp
		/// </summary>
	private:
		void CreateTail(SpiritBolt &spirit);

		static void MoveHumming(Vector3 *&position, Vector3 *&angle, Vector3 *targetPosition, float turn);

		static float TurnAngle(float current, float target, float maxTurn);

		void UpdateBounds();

	public:
		void Draw(GameTime *gameTime) override;

	private:
		void BuildVertices(int &quadIndex);

		void RemoveSelf();

	public:
		virtual ~ScrollOfEvilSpiritEffect();
	};
}
