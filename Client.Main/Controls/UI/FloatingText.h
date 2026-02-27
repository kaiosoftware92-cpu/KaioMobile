#pragma once

#include "UIControl.h"
#include <string>
#include <cmath>

// GameScene.cs
using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI
{
	/// <summary>
	/// Represents a single on-screen floating text notification.
	/// </summary>
	class FloatingText : public UIControl
	{
	private:
		std::wstring Text;
		Color *TextColor;
		float CreationTime = 0;

		// ──────────────────────────── Fields ────────────────────────────
	public:
		virtual ~FloatingText()
		{
			delete _font;
			delete _rawSize;
			delete _center;
		}

		std::wstring getText() const;
		Color *getTextColor() const;

	private:
		SpriteFont *const _font;
		Vector2 *const _rawSize;
		Vector2 *_center;
		long long _jumpsDone = 0;
		float _alpha = 1.0f;

		/// <summary>
		/// Timestamp when this instance was created (seconds since game start).
		/// </summary>
	public:
		float getCreationTime() const;

		// ────────────────────────── Tuning Constants ──────────────────────────
	private:
		static constexpr float LIFETIME_SECONDS = 60.0f; // Total lifespan
		static constexpr float FADE_START_RATIO = 0.80f; // 80% of lifespan, then begin fade-out
		static constexpr float PULSE_FREQ_HZ = 0.5f; // Breathing/pulsing frequency
		static constexpr float PULSE_MIN_ALPHA = 0.65f; // Minimum alpha during pulse
		static constexpr float JUMP_INTERVAL = 10.0f; // Seconds between upward jumps
		static constexpr float JUMP_PIXELS = -25.0f; // Jump offset (negative = upward)
		static constexpr float FONT_SCALE = 0.6f; // Scale relative to original font size

		// ─────────────────────────── Constructors ───────────────────────────
	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public FloatingText(string text, Color color, Vector2 spawnCenter, float creationTime)
		FloatingText(const std::wstring &text, Color *color, Vector2 *spawnCenter, float creationTime);

		// ────────────────────────── Public API ───────────────────────────
		/// <summary>
		/// Updates the vertical center for layout in NotificationManager.
		/// </summary>
		void SetCenterY(float newCenterY);

		/// <summary>
		/// Moves the text up or down by the given delta.
		/// </summary>
		void MoveUp(float deltaY);

	private:
		void UpdatePosition();

	public:
		float getScaledHeight() const;

		// ─────────────────────────── Overrides ───────────────────────────
		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;
	};
}
