#pragma once

#include "../WorldObject.h"
#include <string>
#include <vector>
#include <cmath>
#include <limits>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WalkerObject; }

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Scenes;
using namespace Client::Main::Controls;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Floating damage / crit text above a target.
	/// </summary>
	class DamageTextObject : public WorldObject
	{
	private:
		std::wstring Text;
		Color *TextColor;
		unsigned short TargetId = 0;

		// Public readonly data -------------------------------------------------
	public:
		virtual ~DamageTextObject()
		{
			delete _screenPosition;
			delete _shadowOffset;
			delete _originalColor;
		}

		std::wstring getText() const;
		void setText(const std::wstring &value);
		Color *getTextColor() const;
		void setTextColor(Color *value);
		unsigned short getTargetId() const;
		void setTargetId(unsigned short value);

		// Animation state ------------------------------------------------------
	private:
		float _currentVerticalOffset = 0;
		float _currentHorizontalOffset = 0;
		float _verticalVelocity = 0;
		float _horizontalVelocity = 0;
		float _currentScale = StartScale;
		bool _falling = false;
		float _elapsedTime = 0;
		Vector2 *_screenPosition;

		// Visual-effect helpers ------------------------------------------------
		bool _isCritical = false;
		float _wobbleAmplitude = 0;
		float _wobbleFrequency = 0;
		Vector2 *_shadowOffset;
		float _glowIntensity = 0;
		float _pulsePhase = 0;
		Color *_originalColor;

		// Tunables (already toned down vs. stock) ------------------------------
		static constexpr float MaxVerticalOffset = 60.0f;
		static constexpr float StartScale = 0.4f;
		static constexpr float MaxScale = 1.5f;
		static constexpr float EndScale = 0.2f;
		static constexpr float Lifetime = 2.0f;

		static constexpr float InitialVerticalSpeed = -120.0f;
		static constexpr float HorizontalSpeedRange = 150.0f;
		static constexpr float Gravity = 200.0f;

		// Z offsets for anchor placement
		static constexpr float PlayerHeadBoneTextOffsetZ = 50.0f;
		static constexpr float PlayerModelTopTextOffsetZ = 30.0f;
		static constexpr float MonsterBBoxTopTextOffsetZ = 30.0f;

		// Boldness (glow / shadow / highlight) cut 50 %
		static constexpr float ShadowAlpha = 0.125f; // was 0.25
		static constexpr float GlowAlphaMul = 0.15f; // was 0.30–0.60
		static constexpr float HighlightAlphaMul = 0.075f; // was 0.15

		static System::Collections::Concurrent::ConcurrentBag<DamageTextObject*> *const _pool;

		// ---------------------------------------------------------------------

	public:
		DamageTextObject(const std::wstring &text, unsigned short targetId, Color *color);

		static DamageTextObject *Rent(const std::wstring &text, unsigned short targetId, Color *color);

		void Recycle();

	private:
		void Reset(const std::wstring &text, unsigned short targetId, Color *color);

		// ---------------------------------------------------------------------
		//  Core pipeline
		// ---------------------------------------------------------------------

	public:
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		void DrawAfter(GameTime *gameTime) override;

		// ---------------------------------------------------------------------
		//  Helpers
		// ---------------------------------------------------------------------

	private:
		WalkerObject *ResolveTarget();

		Vector3 *CalculateAnchorPoint(WalkerObject *target);
	};
}
