//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "WaterMistParticleSystem.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

System::Reflection::PropertyInfo *const WaterMistParticleSystem::_outOfViewProperty = typeof(WorldObject)->GetProperty(L"OutOfView");

	float WaterMistParticleSystem::getEmissionRate() const
	{
		return EmissionRate;
	}

	void WaterMistParticleSystem::setEmissionRate(float value)
	{
		EmissionRate = value;
	}

	Vector2 *WaterMistParticleSystem::getScaleRange() const
	{
		return ScaleRange;
	}

	void WaterMistParticleSystem::setScaleRange(Vector2 *value)
	{
		ScaleRange = value;
	}

	Vector2 *WaterMistParticleSystem::getLifetimeRange() const
	{
		return LifetimeRange;
	}

	void WaterMistParticleSystem::setLifetimeRange(Vector2 *value)
	{
		LifetimeRange = value;
	}

	Vector2 *WaterMistParticleSystem::getHorizontalVelocityRange() const
	{
		return HorizontalVelocityRange;
	}

	void WaterMistParticleSystem::setHorizontalVelocityRange(Vector2 *value)
	{
		HorizontalVelocityRange = value;
	}

	Vector2 *WaterMistParticleSystem::getUpwardVelocityRange() const
	{
		return UpwardVelocityRange;
	}

	void WaterMistParticleSystem::setUpwardVelocityRange(Vector2 *value)
	{
		UpwardVelocityRange = value;
	}

	float WaterMistParticleSystem::getUpwardAcceleration() const
	{
		return UpwardAcceleration;
	}

	void WaterMistParticleSystem::setUpwardAcceleration(float value)
	{
		UpwardAcceleration = value;
	}

	Color *WaterMistParticleSystem::getParticleColor() const
	{
		return ParticleColor;
	}

	void WaterMistParticleSystem::setParticleColor(Color *value)
	{
		ParticleColor = value;
	}

	Vector2 *WaterMistParticleSystem::getSpawnRadius() const
	{
		return SpawnRadius;
	}

	void WaterMistParticleSystem::setSpawnRadius(Vector2 *value)
	{
		SpawnRadius = value;
	}

	float WaterMistParticleSystem::getMaxDistance() const
	{
		return MaxDistance;
	}

	void WaterMistParticleSystem::setMaxDistance(float value)
	{
		MaxDistance = value;
	}

	bool WaterMistParticleSystem::getUseDistanceEmissionScaling() const
	{
		return UseDistanceEmissionScaling;
	}

	void WaterMistParticleSystem::setUseDistanceEmissionScaling(bool value)
	{
		UseDistanceEmissionScaling = value;
	}

	bool WaterMistParticleSystem::getUseDistanceScaling() const
	{
		return UseDistanceScaling;
	}

	void WaterMistParticleSystem::setUseDistanceScaling(bool value)
	{
		UseDistanceScaling = value;
	}

	float WaterMistParticleSystem::getMinDistanceScale() const
	{
		return MinDistanceScale;
	}

	void WaterMistParticleSystem::setMinDistanceScale(float value)
	{
		MinDistanceScale = value;
	}

	float WaterMistParticleSystem::getScaleGrowth() const
	{
		return ScaleGrowth;
	}

	void WaterMistParticleSystem::setScaleGrowth(float value)
	{
		ScaleGrowth = value;
	}

	Vector2 *WaterMistParticleSystem::getWind() const
	{
		return Wind;
	}

	void WaterMistParticleSystem::setWind(Vector2 *value)
	{
		Wind = value;
	}

	bool WaterMistParticleSystem::getUseConstantWorldSize() const
	{
		return UseConstantWorldSize;
	}

	void WaterMistParticleSystem::setUseConstantWorldSize(bool value)
	{
		UseConstantWorldSize = value;
	}

	float WaterMistParticleSystem::getReferenceDistance() const
	{
		return ReferenceDistance;
	}

	void WaterMistParticleSystem::setReferenceDistance(float value)
	{
		ReferenceDistance = value;
	}

	WaterMistParticleSystem::WaterMistParticleSystem()
	{
		// Particle systems render after all solid and transparent objects
		// They use 2D sprites so they don't interact with 3D depth buffer properly
		setIsTransparent(false);
		setAffectedByTransparency(false); // Render in "solid in front" pass, after everything else
		setBlendState(getBlendState()->Additive);

		// Large local bbox to prevent frustum culling - particles handle their own culling
		BoundingBox tempVar(new Vector3(-5000, -5000, -5000), new Vector3(5000, 5000, 5000));
		setBoundingBoxLocal(&tempVar);
	}

	Task *WaterMistParticleSystem::LoadContent()
	{
		GenerateProceduralTexture();
		return Task->CompletedTask;
	}

	void WaterMistParticleSystem::GenerateProceduralTexture()
	{
		constexpr int size = 64; // Larger for better quality
		auto device = GraphicsManager::getInstance()->getGraphicsDevice();
		_texture = new Texture2D(device, size, size);

		auto pixels = std::vector<Color*>(size * size);
		float center = size * 0.5f;
		float maxRadius = center;

		for (int y = 0; y < size; y++)
		{
			for (int x = 0; x < size; x++)
			{
				float dx = x - center + 0.5f;
				float dy = y - center + 0.5f;
				float dist = MathF::Sqrt(dx * dx + dy * dy);

				// Smooth falloff - brighter in center
				float t = MathHelper::Clamp(1.0f - dist / maxRadius, 0.0f, 1.0f);

				// Smoothstep for soft edges
				float alpha = t * t * (3.0f - 2.0f * t);

				pixels[y * size + x] = new Color(static_cast<unsigned char>(255), static_cast<unsigned char>(255), static_cast<unsigned char>(255), static_cast<unsigned char>(alpha * 255));
			}
		}

		_texture->SetData(pixels);
		_textureCenter = new Vector2(size * 0.5f, size * 0.5f);
	}

	float WaterMistParticleSystem::RandomRange(float min, float max)
	{
		return min + static_cast<float>(_random->NextDouble()) * (max - min);
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
