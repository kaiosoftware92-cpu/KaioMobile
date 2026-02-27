#include "AngleUtils.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Core::Utilities
{

	float AngleUtils::NormalizeDegrees360(float degrees)
	{
		degrees %= 360.0f;
		if (degrees < 0.0f)
		{
			degrees += 360.0f;
		}
		return degrees;
	}

	float AngleUtils::CreateAngleDegrees(float x1, float y1, float x2, float y2)
	{
		float dx = x2 - x1;
		float dy = y2 - y1;

		// Bearing-style angle (north-up reference), equivalent to the SourceMain5.2 CreateAngle implementation.
		float deg = MathHelper::ToDegrees(MathF::Atan2(dx, -dy));
		return NormalizeDegrees360(deg);
	}

	float AngleUtils::WrapAngle(float radians)
	{
		return MathHelper::WrapAngle(radians);
	}
}
