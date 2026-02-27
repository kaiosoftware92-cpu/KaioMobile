#pragma once

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls
{
	/// <summary>
	/// Immutable snapshot of a dynamic light used for throttled lighting updates.
	/// </summary>
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: public readonly struct DynamicLightSnapshot
	class DynamicLightSnapshot
	{
	private:
		Vector3 *Position;
		Vector3 *Color;
		float Radius = 0;
		float Intensity = 0;

	public:
		Vector3 *getPosition() const;
		Vector3 *getColor() const;
		float getRadius() const;
		float getIntensity() const;

		DynamicLightSnapshot(Vector3 *position, Vector3 *color, float radius, float intensity);

		DynamicLightSnapshot() = default;
	};
}

