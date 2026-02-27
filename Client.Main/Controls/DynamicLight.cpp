#include "DynamicLight.h"

using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Objects;

namespace Client::Main::Controls
{

	WorldObject *DynamicLight::getOwner() const
	{
		return Owner;
	}

	void DynamicLight::setOwner(WorldObject *value)
	{
		Owner = value;
	}

	Vector3 *DynamicLight::getPosition() const
	{
		return Position;
	}

	void DynamicLight::setPosition(Vector3 *value)
	{
		Position = value;
	}

	Vector3 *DynamicLight::getColor() const
	{
		return Color;
	}

	void DynamicLight::setColor(Vector3 *value)
	{
		Color = value;
	}

	float DynamicLight::getRadius() const
	{
		return Radius;
	}

	void DynamicLight::setRadius(float value)
	{
		Radius = value;
	}

	float DynamicLight::getIntensity() const
	{
		return Intensity;
	}

	void DynamicLight::setIntensity(float value)
	{
		Intensity = value;
	}
}
