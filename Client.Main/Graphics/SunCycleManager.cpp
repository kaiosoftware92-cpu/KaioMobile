#include "SunCycleManager.h"
#include "../Constants.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Graphics
{

float SunCycleManager::AmbientMultiplier = 1.0f;
float SunCycleManager::SunStrengthMultiplier = 1.0f;
float SunCycleManager::_currentTimeOfDay = 0;
float SunCycleManager::_sunAltitude = 0;
Vector3 *SunCycleManager::_baseSunDirection;

	Vector3 *SunCycleManager::getBaseSunDirection()
	{
		return _baseSunDirection;
	}

	float SunCycleManager::getCurrentTimeOfDay()
	{
		return _currentTimeOfDay;
	}

	float SunCycleManager::getSunAltitude()
	{
		return _sunAltitude;
	}

	bool SunCycleManager::getIsNight()
	{
		return _sunAltitude < 0;
	}

	float SunCycleManager::getAmbientMultiplier()
	{
		return AmbientMultiplier;
	}

	void SunCycleManager::setAmbientMultiplier(float value)
	{
		AmbientMultiplier = value;
	}

	float SunCycleManager::getSunStrengthMultiplier()
	{
		return SunStrengthMultiplier;
	}

	void SunCycleManager::setSunStrengthMultiplier(float value)
	{
		SunStrengthMultiplier = value;
	}

	SunCycleManager::StaticConstructor::StaticConstructor()
	{
		// Store the initial sun direction as base reference
		_baseSunDirection = Constants::SUN_DIRECTION;
		if (_baseSunDirection->LengthSquared() < 0.001f)
		{
			_baseSunDirection = new Vector3(-1.0f, 0.0f, -1.0f);
		}
		_baseSunDirection->Normalize();
	}

SunCycleManager::StaticConstructor SunCycleManager::staticConstructor;

	void SunCycleManager::Update()
	{
		if (!Constants::ENABLE_DAY_NIGHT_CYCLE)
		{
			return;
		}

		// Get current real time
		DateTime now = DateTime::Now;
		float realHours = static_cast<float>(now.TimeOfDay.TotalHours);

		// Apply speed multiplier (1 = real-time, higher = faster)
		// For multiplied time, we use elapsed time from midnight
		float gameHours = realHours * Constants::DAY_NIGHT_SPEED_MULTIPLIER;
		_currentTimeOfDay = gameHours % 24.0f;

		// Calculate sun position on a circular arc
		// 6:00 = sunrise (east), 12:00 = noon (zenith), 18:00 = sunset (west), 0:00 = midnight (nadir)
		// Using a simple sinusoidal model for sun altitude

		// Convert hours to radians: 0h = -PI/2 (nadir), 6h = 0 (rise), 12h = PI/2 (zenith), 18h = PI (set)
		float hourAngle = (_currentTimeOfDay - 6.0f) / 24.0f * MathHelper::TwoPi;

		// Sun altitude: sin curve with peak at noon (12:00)
		_sunAltitude = MathF::Sin(hourAngle);

		// Sun azimuth: rotates around the horizon
		// At 6:00 sun rises in east (+X), at 12:00 it's south/overhead, at 18:00 it sets in west (-X)
		float azimuthAngle = (_currentTimeOfDay - 6.0f) / 12.0f * MathHelper::Pi;

		// Calculate sun direction vector
		// X: east-west movement (positive = east, negative = west)
		// Y: north-south (keep minimal for simplicity)
		// Z: up-down (altitude)
		float horizontalComponent = MathF::Cos(hourAngle);
		float sunX = MathF::Cos(azimuthAngle) * std::max(0.3f, MathF::Abs(horizontalComponent));
		float sunY = MathF::Sin(azimuthAngle) * 0.3f; // Slight north-south movement
		float sunZ = -_sunAltitude; // Negative because sun direction points FROM light TO scene

		Vector3 *newSunDir = new Vector3(sunX, sunY, sunZ);
		if (newSunDir->LengthSquared() > 0.001f)
		{
			newSunDir->Normalize();
			Constants::SUN_DIRECTION = newSunDir;
		}

		// Calculate lighting multipliers based on sun altitude
		// Smooth transition using smoothstep-like curve
		if (_sunAltitude > 0.1f)
		{
			// Daytime
			setSunStrengthMultiplier(1.0f);
			setAmbientMultiplier(1.0f);
		}
		else if (_sunAltitude > -0.1f)
		{
			// Dawn/Dusk transition (-0.1 to 0.1)
			float t = (_sunAltitude + 0.1f) / 0.2f; // 0 to 1
			t = t * t * (3.0f - 2.0f * t); // Smoothstep
			setSunStrengthMultiplier(t);
			setAmbientMultiplier(0.5f + 0.5f * t); // 0.5 at night, 1.0 at day
		}
		else
		{
			// Night
			setSunStrengthMultiplier(0.0f);
			setAmbientMultiplier(0.5f);
		}

		delete newSunDir;
	}

	float SunCycleManager::GetEffectiveSunStrength()
	{
		if (!Constants::ENABLE_DAY_NIGHT_CYCLE)
		{
			return Constants::SUN_STRENGTH;
		}

		return Constants::SUN_STRENGTH * getSunStrengthMultiplier();
	}

	float SunCycleManager::GetEffectiveShadowStrength()
	{
		if (!Constants::ENABLE_DAY_NIGHT_CYCLE)
		{
			return Constants::SUN_SHADOW_STRENGTH;
		}

		return Constants::SUN_SHADOW_STRENGTH * getSunStrengthMultiplier();
	}

	std::wstring SunCycleManager::GetDebugInfo()
	{
		if (!Constants::ENABLE_DAY_NIGHT_CYCLE)
		{
			return L"Day-Night: Off";
		}

		int hours = static_cast<int>(_currentTimeOfDay);
		int minutes = static_cast<int>((_currentTimeOfDay - hours) * 60);
		std::wstring period = getIsNight() ? L"Night" : L"Day";
		return std::wstring::Format(L"Time: {0:D2}:{1:D2} ({2}) Alt:{3:F2}", hours, minutes, period, _sunAltitude);
	}

	void SunCycleManager::ResetToDefault()
	{
		Constants::SUN_DIRECTION = _baseSunDirection;
		setSunStrengthMultiplier(1.0f);
		setAmbientMultiplier(1.0f);
	}
}
