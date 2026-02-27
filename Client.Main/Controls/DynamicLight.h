#pragma once

using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Objects;

namespace Client::Main::Controls
{
	/// <summary>
	/// Simple dynamic light source used for terrain and object lighting.
	/// </summary>
	class DynamicLight
	{
	private:
		WorldObject *Owner;
		Vector3 *Position;
		Vector3 *Color = Vector3::One;
		float Radius = 200.0f;
		float Intensity = 1.0f;

		/// <summary>The WorldObject that owns this light source.</summary>
	public:
		WorldObject *getOwner() const;
		void setOwner(WorldObject *value);

		/// <summary>World position of the light.</summary>
		Vector3 *getPosition() const;
		void setPosition(Vector3 *value);

		/// <summary>RGB color of the light in the 0..1 range.</summary>
		Vector3 *getColor() const;
		void setColor(Vector3 *value);

		/// <summary>Effective radius of the light.</summary>
		float getRadius() const;
		void setRadius(float value);

		/// <summary>Light intensity multiplier.</summary>
		float getIntensity() const;
		void setIntensity(float value);
	};
}
