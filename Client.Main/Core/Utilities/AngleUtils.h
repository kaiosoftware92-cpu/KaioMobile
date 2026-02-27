#pragma once

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Core::Utilities
{
	class AngleUtils final
	{
	public:
		static float NormalizeDegrees360(float degrees);

		/// <summary>
		/// Returns a 0..360 degree angle from (x1,y1) to (x2,y2) matching the original MU client CreateAngle():
		/// 0 = up, 90 = right, 180 = down, 270 = left (screen space, Y grows downward).
		/// </summary>
		static float CreateAngleDegrees(float x1, float y1, float x2, float y2);

		static float WrapAngle(float radians);
	};
}
