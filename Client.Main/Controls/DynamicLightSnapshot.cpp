#include "DynamicLightSnapshot.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls
{

	Vector3 *DynamicLightSnapshot::getPosition() const
	{
		return Position;
	}

	Vector3 *DynamicLightSnapshot::getColor() const
	{
		return Color;
	}

	float DynamicLightSnapshot::getRadius() const
	{
		return Radius;
	}

	float DynamicLightSnapshot::getIntensity() const
	{
		return Intensity;
	}

	DynamicLightSnapshot::DynamicLightSnapshot(Vector3 *position, Vector3 *color, float radius, float intensity)
	{
		Position = position;
		Color = color;
		Radius = radius;
		Intensity = intensity;
	}
}
