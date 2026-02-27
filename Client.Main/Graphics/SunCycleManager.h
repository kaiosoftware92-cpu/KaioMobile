#pragma once

#include <string>

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Graphics
{
	/// <summary>
	/// Manages the day-night cycle by calculating sun direction based on real time.
	/// The sun moves across the sky simulating realistic day/night transitions.
	/// </summary>
	class SunCycleManager final
	{
	private:
		static float AmbientMultiplier;
		static float SunStrengthMultiplier;

		// Cached values for ambient/strength modulation
		static float _currentTimeOfDay; // 0-24 hours
		static float _sunAltitude; // -1 to 1 (negative = below horizon)
		static Vector3 *_baseSunDirection;

		/// <summary>
		/// Returns the original (configured) sun direction, normalized and unaffected by runtime day-night updates.
		/// Use this for static/baked lighting that should not depend on current time-of-day.
		/// </summary>
	public:
		static Vector3 *getBaseSunDirection();

		/// <summary>
		/// Current time of day in hours (0-24).
		/// </summary>
		static float getCurrentTimeOfDay();

		/// <summary>
		/// Current sun altitude (-1 = midnight nadir, 0 = horizon, 1 = noon zenith).
		/// </summary>
		static float getSunAltitude();

		/// <summary>
		/// Whether it's currently night (sun below horizon).
		/// </summary>
		static bool getIsNight();

		/// <summary>
		/// Ambient light multiplier based on time of day (0.2 at night, 1.0 at noon).
		/// </summary>
		static float getAmbientMultiplier();
		static void setAmbientMultiplier(float value);

		/// <summary>
		/// Sun strength multiplier based on time of day (0 at night, 1.0 at noon).
		/// </summary>
		static float getSunStrengthMultiplier();
		static void setSunStrengthMultiplier(float value);

	private:
		class StaticConstructor
		{
		public:
			StaticConstructor();
		};

	private:
		static SunCycleManager::StaticConstructor staticConstructor;


		/// <summary>
		/// Updates the sun position based on real-world time.
		/// Call this every frame when day-night cycle is enabled.
		/// </summary>
	public:
		static void Update();

		/// <summary>
		/// Gets the effective sun strength considering time of day.
		/// </summary>
		static float GetEffectiveSunStrength();

		/// <summary>
		/// Gets the effective shadow strength considering time of day.
		/// </summary>
		static float GetEffectiveShadowStrength();

		/// <summary>
		/// Gets a debug string showing current time info.
		/// </summary>
		static std::wstring GetDebugInfo();

		/// <summary>
		/// Resets the sun direction to its original value when cycle is disabled.
		/// </summary>
		static void ResetToDefault();
	};
}
