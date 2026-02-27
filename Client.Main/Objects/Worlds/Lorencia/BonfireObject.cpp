//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BonfireObject.h"
#include "../../../Controls/WalkableWorldControl.h"
#include "../../../Controllers/SoundController.h"
#include "../../../Constants.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Objects::Effects;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{

Random *const BonfireObject::_random = new Random();
Texture2D *BonfireObject::_sparkTexture;
Texture2D *BonfireObject::_smokeTexture;
Vector2 *BonfireObject::_textureCenter;

	BonfireObject::BonfireObject()
	{
		setLightEnabled(true);
		setBlendMesh(1);

		_timeOffset = static_cast<float>(_random->NextDouble()) * 1000.0f;

		_dynamicLight = new DynamicLight();
		_dynamicLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.7f, 0.4f);
		_dynamicLight->setColor(&tempVar);
		_dynamicLight->setRadius(450.0f);
		_dynamicLight->setIntensity(1.2f);

		_topFlames = std::vector<FireHik01Effect*>();
		_middleFlames = std::vector<FireHik02Effect*>();
		_baseFlames = std::vector<FireHik03Effect*>();
		_individualWindTimes = std::vector<float>();
		_individualWindStrengths = std::vector<float>();
		_scaleOffsets = std::vector<float>();

		for (int i = 0; i < FLAME_COUNT; i++)
		{
			auto topFlame = new FireHik01Effect();
			auto middleFlame = new FireHik02Effect();
			auto baseFlame = new FireHik03Effect();

			getChildren()->Add(topFlame);
			getChildren()->Add(middleFlame);
			getChildren()->Add(baseFlame);

			_topFlames.push_back(topFlame);
			_middleFlames.push_back(middleFlame);
			_baseFlames.push_back(baseFlame);

			_individualWindTimes.push_back(static_cast<float>(_random->NextDouble()) * MathHelper::TwoPi);
			_individualWindStrengths.push_back(static_cast<float>(_random->NextDouble()) * MAX_WIND_STRENGTH);
			_scaleOffsets.push_back(static_cast<float>(_random->NextDouble()) * MathHelper::TwoPi);

//C# TO C++ CONVERTER TODO TASK: A 'delete baseFlame' statement was not added since baseFlame was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete middleFlame' statement was not added since middleFlame was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete topFlame' statement was not added since topFlame was passed to a method or constructor. Handle memory management manually.
		}

		// Initialize sparks system
		_sparkPositions = std::vector<Vector3*>(SPARK_COUNT);
		_sparkVelocities = std::vector<Vector3*>(SPARK_COUNT);
		_sparkLifetimes = std::vector<float>(SPARK_COUNT);
		_sparkMaxLifetimes = std::vector<float>(SPARK_COUNT);

		for (int i = 0; i < SPARK_COUNT; i++)
		{
			_sparkLifetimes[i] = -static_cast<float>(_random->NextDouble()) * 0.8f;
		}

		// Initialize smoke particle arrays
		_smokePositions = std::vector<Vector3*>(SMOKE_PARTICLE_COUNT);
		_smokeVelocities = std::vector<Vector3*>(SMOKE_PARTICLE_COUNT);
		_smokeLives = std::vector<float>(SMOKE_PARTICLE_COUNT);
		_smokeMaxLives = std::vector<float>(SMOKE_PARTICLE_COUNT);
		_smokeScales = std::vector<float>(SMOKE_PARTICLE_COUNT);
		_smokeRotations = std::vector<float>(SMOKE_PARTICLE_COUNT);

		for (int i = 0; i < SMOKE_PARTICLE_COUNT; i++)
		{
			_smokeLives[i] = -static_cast<float>(_random->NextDouble()) * 2.0f;
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BonfireObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Object1/Bonfire01.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		// Generate textures once (shared between all bonfires)
		if (_sparkTexture == nullptr || _smokeTexture == nullptr)
		{
			GenerateProceduralTextures();
		}

		// Add the dynamic light to the world when the object is loaded.
		if (getWorld() != nullptr)
		{
			getWorld()->getTerrain()->AddDynamicLight(_dynamicLight);
		}
	}

	void BonfireObject::GenerateProceduralTextures()
	{
		constexpr int size = 32;
		auto device = GraphicsManager::getInstance()->getGraphicsDevice();
		float center = size * 0.5f;
		float maxRadius = center;

		// Generate spark texture - bright center, sharp falloff
		_sparkTexture = new Texture2D(device, size, size);
		auto sparkPixels = std::vector<Color*>(size * size);

		for (int y = 0; y < size; y++)
		{
			for (int x = 0; x < size; x++)
			{
				float dx = x - center + 0.5f;
				float dy = y - center + 0.5f;
				float dist = MathF::Sqrt(dx * dx + dy * dy);

				float t = MathHelper::Clamp(1.0f - dist / maxRadius, 0.0f, 1.0f);
				// Sharp bright center
				float intensity = t * t * t;

				sparkPixels[y * size + x] = new Color(intensity, intensity, intensity, intensity);
			}
		}
		_sparkTexture->SetData(sparkPixels);

		// Generate smoke texture - soft edges
		_smokeTexture = new Texture2D(device, size, size);
		auto smokePixels = std::vector<Color*>(size * size);

		for (int y = 0; y < size; y++)
		{
			for (int x = 0; x < size; x++)
			{
				float dx = x - center + 0.5f;
				float dy = y - center + 0.5f;
				float dist = MathF::Sqrt(dx * dx + dy * dy);

				float t = MathHelper::Clamp(1.0f - dist / maxRadius, 0.0f, 1.0f);
				float alpha = t * t * (3.0f - 2.0f * t);
				alpha *= alpha;

				smokePixels[y * size + x] = new Color(alpha, alpha, alpha, alpha);
			}
		}
		_smokeTexture->SetData(smokePixels);

		_textureCenter = new Vector2(size * 0.5f, size * 0.5f);
	}

	void BonfireObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		// Use the offset time for all calculations to desynchronize.
		auto time = static_cast<float>(gameTime->TotalGameTime.TotalSeconds) + _timeOffset;
		auto deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		UpdateIndividualWindEffects(time);
		auto baseLuminosity = CalculateBaseLuminosity(time);
		_basePosition = getBoneTransform()[3]->Translation;

		// Update both the visual effects and the dynamic light.
		UpdateDynamicLight(baseLuminosity);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
