//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "SkyCloudSystem.h"
#include "../../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Scenes;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Icarus
{

	int SkyCloudParticle::getLayer() const
	{
		return Layer;
	}

	void SkyCloudParticle::setLayer(int value)
	{
		Layer = value;
	}

	SkyCloudParticle::SkyCloudParticle(Vector3 *position, Vector3 *velocity, float maxLife, float scale, float rotation, float rotationSpeed, int layerIndex, float initialLifeFraction)
	{
		Reset(position, velocity, maxLife, scale, rotation, rotationSpeed, layerIndex, initialLifeFraction);
	}

	void SkyCloudParticle::Reset(Vector3 *position, Vector3 *velocity, float maxLife, float scale, float rotation, float rotationSpeed, int layerIndex, float initialLifeFraction)
	{
		Position = position;
		Velocity = velocity;
		MaxLife = maxLife;
		float clampedLifeFraction = MathHelper::Clamp(initialLifeFraction, 0.001f, 1.0f);
		Life = maxLife * clampedLifeFraction;
		Scale = scale;
		Rotation = rotation;
		RotationSpeed = rotationSpeed;
		Color = Color->White;
		FadeInTime = maxLife * 0.2f; // 20% of life for fade in
		FadeOutTime = maxLife * 0.3f; // 30% of life for fade out
		BaseAlpha = 0.3f + (scale / 1000.0f) * 0.1f; // Much lower base alpha to prevent white screen
		float timeFromStart = MaxLife - Life;
		float fadeAlpha = 1.0f;
		if (timeFromStart < FadeInTime)
		{
			float fadeProgress = FadeInTime > 0.0f ? timeFromStart / FadeInTime : 1.0f;
			fadeAlpha = fadeProgress * fadeProgress * (3.0f - 2.0f * fadeProgress);
		}
		else if (Life < FadeOutTime)
		{
			float fadeProgress = FadeOutTime > 0.0f ? Life / FadeOutTime : 1.0f;
			fadeAlpha = fadeProgress * fadeProgress * (3.0f - 2.0f * fadeProgress);
		}
		Alpha = MathHelper::Clamp(BaseAlpha * fadeAlpha, 0.0f, 0.8f);
		AlphaVariation = 0.0f;

		// Fixed deformation per particle (won't change during lifetime)
		auto random = new Random(position->GetHashCode()); // Deterministic based on position
		ScaleX = scale * (0.8f + random->NextSingle() * 0.4f); // 80-120% of base scale
		ScaleY = scale * (0.8f + random->NextSingle() * 0.4f); // 80-120% of base scale

		setLayer(layerIndex);

		delete random;
	}

	void SkyCloudParticle::Update(GameTime *gameTime, Vector3 *gravity, Vector3 *wind)
	{
		float delta = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		// Movement
		Position += Velocity * delta * 1.5f;
		Position += wind * delta * 1.2f;

		// Turbulence
		float time = static_cast<float>(gameTime->TotalGameTime.TotalSeconds);
		Vector3 *turbulence = new Vector3(MathF::Sin(time * 0.15f + Position->X * 0.008f) * 0.2f, MathF::Cos(time * 0.12f + Position->Y * 0.008f) * 0.2f, MathF::Sin(time * 0.08f) * 0.1f);
		Position += turbulence * delta;

		// Rotation
		Rotation += RotationSpeed * delta * 0.2f;

		// Life and alpha
		Life -= delta;
		float timeFromStart = MaxLife - Life;

		// Smooth fade transitions
		float fadeAlpha = 1.0f;
		if (timeFromStart < FadeInTime)
		{
			float fadeProgress = timeFromStart / FadeInTime;
			fadeAlpha = fadeProgress * fadeProgress * (3.0f - 2.0f * fadeProgress);
		}
		else if (Life < FadeOutTime)
		{
			float fadeProgress = Life / FadeOutTime;
			fadeAlpha = fadeProgress * fadeProgress * (3.0f - 2.0f * fadeProgress);
		}

		// Gentle alpha variation
		float uniqueOffset = Position->X * 0.0003f + Position->Y * 0.0002f;
		AlphaVariation = MathF::Sin(time * 0.01f + uniqueOffset) * 0.1f;

		Alpha = (BaseAlpha + AlphaVariation) * fadeAlpha;
		Alpha = MathHelper::Clamp(Alpha, 0.0f, 0.8f);

		// Scale growth
		Scale += delta * 0.03f;

		delete turbulence;
	}

	bool SkyCloudParticle::getIsAlive() const
	{
		return Life > 0;
	}

	SkyCloudSystem::SkyCloudSystem()
	{
		// Set a very large bounding box to ensure frustum culling doesn't hide the cloud system
		// Particles are spread across the entire sky, so the bounding box must cover a large area
		BoundingBox tempVar(new Vector3(-20000, -20000, -500), new Vector3(20000, 20000, 500));
		setBoundingBoxLocal(&tempVar);
	}

const std::vector<float> SkyCloudSystem::LayerHeights = {-100.0f, 0.0f, 150.0f};
const std::vector<Vector3*> SkyCloudSystem::LayerWinds =
{
	new Vector3(20.0f, 10.0f, 0),
	new Vector3(25.0f, 13.0f, 0),
	new Vector3(35.0f, 20.0f, 0)
};

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *SkyCloudSystem::Load()
	{
		// Load cloud textures
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await TextureLoader::getInstance()->Prepare(L"Effect/clouds.jpg");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await TextureLoader::getInstance()->Prepare(L"Effect/cloudLight.jpg");
			_cloudTexture = TextureLoader::getInstance()->GetTexture2D(L"Effect/clouds.jpg");
			_cloudLightTexture = TextureLoader::getInstance()->GetTexture2D(L"Effect/cloudLight.jpg");
		}
		catch (const std::runtime_error &ex)
		{
			// Fallback to default textures if cloud textures are not available
			_cloudTexture = GraphicsManager::getInstance()->getPixel();
			_cloudLightTexture = GraphicsManager::getInstance()->getPixel();
			System::Diagnostics::Debug::WriteLine(StringHelper::formatSimple(L"Cloud texture loading failed: {0}", ex.what()));
		}

		// Initialize particle rendering
		_vertices = std::vector<VertexPositionColorTexture*>(_maxParticles * 4);
		_indices = std::vector<short>(_maxParticles * 6);

		// Setup indices for quads
		for (int i = 0; i < _maxParticles; i++)
		{
			int vertexIndex = i * 4;
			int indexIndex = i * 6;

			_indices[indexIndex] = static_cast<short>(vertexIndex);
			_indices[indexIndex + 1] = static_cast<short>(vertexIndex + 1);
			_indices[indexIndex + 2] = static_cast<short>(vertexIndex + 2);
			_indices[indexIndex + 3] = static_cast<short>(vertexIndex);
			_indices[indexIndex + 4] = static_cast<short>(vertexIndex + 2);
			_indices[indexIndex + 5] = static_cast<short>(vertexIndex + 3);
		}

		// Create effect for particle rendering
		_effect = new BasicEffect(MuGame::getInstance()->GraphicsDevice);
		_effect->VertexColorEnabled = true;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
