//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "FireLightObject.h"
#include "../../WorldObjectFactory.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{

Random *const FireLightObject::_random = new Random();

	FireLightObject::FireLightObject()
	{
		setLightEnabled(true);
		setBlendMesh(2);

		// We use the static random instance to get a unique offset.
		_timeOffset = static_cast<float>(_random->NextDouble()) * 1000.0f;

		_dynamicLight = new DynamicLight();
		_dynamicLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.7f, 0.4f);
		_dynamicLight->setColor(&tempVar);
		_dynamicLight->setRadius(400.0f);
		_dynamicLight->setIntensity(1.5f);
		_dynamicLight->setPosition(Vector3::Zero);

		// Initializing effect lists
		_topFlames = std::vector<FireHik01Effect*>();
		_middleFlames = std::vector<FireHik02Effect*>();
		_baseFlames = std::vector<FireHik03Effect*>();
		_individualWindTimes = std::vector<float>();
		_individualWindStrengths = std::vector<float>();
		_scaleOffsets = std::vector<float>();

		// Initializing parameters for each of the FLAME_COUNT effects
		for (int i = 0; i < FLAME_COUNT; i++)
		{
			_individualWindTimes.push_back(static_cast<float>(_random->NextDouble()) * MathHelper::TwoPi);
			_individualWindStrengths.push_back(static_cast<float>(_random->NextDouble()) * MAX_WIND_STRENGTH);
			_scaleOffsets.push_back(static_cast<float>(_random->NextDouble()) * MathHelper::TwoPi);
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *FireLightObject::Load()
	{
		auto idx = std::to_wstring(getType() - static_cast<unsigned short>(ModelType::FireLight01) + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object1/FireLight{0}.bmd", idx)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		if (getWorld() != nullptr)
		{
			UpdateDynamicLight(1.0f);
			getWorld()->getTerrain()->AddDynamicLight(_dynamicLight);
			for (int i = 0; i < FLAME_COUNT; i++)
			{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
				auto topFlame = dynamic_cast<FireHik01Effect*>(WorldObjectFactory::CreateObject(getWorld(), typeof(FireHik01Effect)));
				if (topFlame != nullptr)
				{
					_topFlames.push_back(topFlame);
				}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
				auto middleFlame = dynamic_cast<FireHik02Effect*>(WorldObjectFactory::CreateObject(getWorld(), typeof(FireHik02Effect)));
				if (middleFlame != nullptr)
				{
					_middleFlames.push_back(middleFlame);
				}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
				auto baseFlame = dynamic_cast<FireHik03Effect*>(WorldObjectFactory::CreateObject(getWorld(), typeof(FireHik03Effect)));
				if (baseFlame != nullptr)
				{
					_baseFlames.push_back(baseFlame);
				}
			}
		}
		else
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(L"World was not set in FireLightObject during Load.");
		}
	}

	void FireLightObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		// Use the offset time for all calculations.
		float time = static_cast<float>(gameTime->TotalGameTime.TotalSeconds) + _timeOffset;
		float elapsed = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		if (getType() == 51)
		{
			UpdateIndividualWindEffects(time, elapsed);
			float baseLuminosity = CalculateBaseLuminosity(time);

			// Use stable position based on object rotation (avoid float comparison instability)
			// Check if object is rotated (Down.Y close to -1 means upright)
			bool isRotated = getWorldPosition()->Down.Y > -0.9f;
			if (isRotated)
			{
				_basePosition = getBoneTransform()[1]->Translation + new Vector3(40.0f, 30.0f, 0.0f);
			}
			else
			{
				_basePosition = getBoneTransform()[1]->Translation + new Vector3(0.0f, 0.0f, 0.0f);
			}

			UpdateDynamicLight(baseLuminosity);
			UpdateFireEffects(time, baseLuminosity, elapsed);
		}
		else if (getType() == 50)
		{
			UpdateIndividualWindEffects(time, elapsed);
			float baseLuminosity = CalculateBaseLuminosity(time);
			_basePosition = getBoneTransform()[0]->Translation + new Vector3(0.0f, 0.0f, 150.0f);
			UpdateDynamicLight(baseLuminosity);
			UpdateFireEffects(time, baseLuminosity, elapsed);
		}
	}

	void FireLightObject::UpdateDynamicLight(float intensity)
	{
		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() == nullptr)
		{
			return;
		}

		_dynamicLight->setPosition(GetLightAnchorWorld());
		_dynamicLight->setIntensity(intensity);
	}

	Vector3 *FireLightObject::GetLightAnchorWorld()
	{
		// Match flame position calculation - use translation + offset (not full matrix transform)
		// This ensures light stays aligned with flame textures regardless of object rotation
		return getWorldPosition()->Translation + _basePosition + new Vector3(0.0f, OFFSET_Y, _baseHeight + MIDDLE_FLAME_ADDITIONAL_Z);
	}

	void FireLightObject::UpdateIndividualWindEffects(float time, float elapsed)
	{
		for (int i = 0; i < FLAME_COUNT; i++)
		{
			_individualWindTimes[i] += WIND_CHANGE_SPEED * elapsed * (1 + static_cast<float>(_random->NextDouble()) * 0.2f);
			_individualWindStrengths[i] = CalculateIndividualWindStrength(i, time);
		}
	}

	float FireLightObject::CalculateIndividualWindStrength(int index, float time)
	{
		float baseWind = static_cast<float>(std::sin(_individualWindTimes[index]));
		float randomOffset = static_cast<float>(std::sin(time * (1.5f + index * 0.2f)));
		return (baseWind * 0.7f + randomOffset * 0.3f) * MAX_WIND_STRENGTH;
	}

	float FireLightObject::CalculateBaseLuminosity(float time)
	{
		return 0.9f + static_cast<float>(std::sin(time * 5.5f)) * 0.2f + static_cast<float>(std::sin(time * 9.0f)) * 0.1f;
	}

	Vector3 *FireLightObject::CalculateIndividualFlameOffset(int index, float time, float baseFrequency, float amplitude)
	{
		float individualPhase = _individualWindTimes[index];
		Vector3 *windOffset = _individualWindStrengths[index] * new Vector3(1.0f, 0.4f, 0.0f);

		return new Vector3(static_cast<float>(std::sin(time * baseFrequency + individualPhase)) * amplitude * (0.8f + static_cast<float>(_random->NextDouble()) * 0.4f), static_cast<float>(std::cos(time * baseFrequency * 0.9f + individualPhase)) * amplitude * (0.7f + static_cast<float>(_random->NextDouble()) * 0.3f), static_cast<float>(std::sin(time * (baseFrequency * 1.1f) + individualPhase)) * (amplitude * 0.4f)) + windOffset;
	}

	void FireLightObject::UpdateFireEffects(float time, float baseLuminosity, float elapsed)
	{
		float turbulence = CalculateTurbulence(time);
		for (int i = 0; i < FLAME_COUNT; i++)
		{
			_scaleOffsets[i] += SCALE_CHANGE_SPEED * elapsed;
			UpdateBaseFlame(i, time, baseLuminosity, turbulence);
			UpdateMiddleFlame(i, time, baseLuminosity, turbulence);
			UpdateTopFlame(i, time, baseLuminosity, turbulence);
		}
	}

	float FireLightObject::CalculateTurbulence(float time)
	{
		return 1.0f + static_cast<float>(std::sin(time * 4.0f) * 0.12f + std::sin(time * 9.0f) * 0.06f + std::sin(time * 15.0f) * 0.03f);
	}

	float FireLightObject::CalculateFlameScale(int index, float baseScale, float turbulence, float time)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
