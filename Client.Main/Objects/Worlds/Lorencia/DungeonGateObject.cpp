//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DungeonGateObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{

Random *const DungeonGateObject::_random = new Random();

	std::vector<FireHik01Effect*> DungeonGateObject::FlameSet::getTopFlames() const
	{
		return TopFlames;
	}

	std::vector<FireHik02Effect*> DungeonGateObject::FlameSet::getMiddleFlames() const
	{
		return MiddleFlames;
	}

	std::vector<FireHik03Effect*> DungeonGateObject::FlameSet::getBaseFlames() const
	{
		return BaseFlames;
	}

	std::vector<float> DungeonGateObject::FlameSet::getIndividualWindTimes() const
	{
		return IndividualWindTimes;
	}

	std::vector<float> DungeonGateObject::FlameSet::getIndividualWindStrengths() const
	{
		return IndividualWindStrengths;
	}

	std::vector<float> DungeonGateObject::FlameSet::getScaleOffsets() const
	{
		return ScaleOffsets;
	}

	Vector3 *DungeonGateObject::FlameSet::getBasePosition() const
	{
		return BasePosition;
	}

	void DungeonGateObject::FlameSet::setBasePosition(Vector3 *value)
	{
		BasePosition = value;
	}

	float DungeonGateObject::FlameSet::getTimeOffset() const
	{
		return TimeOffset;
	}

	void DungeonGateObject::FlameSet::setTimeOffset(float value)
	{
		TimeOffset = value;
	}

	DynamicLight *DungeonGateObject::FlameSet::getLight() const
	{
		return Light;
	}

	DungeonGateObject::DungeonGateObject()
	{
		setLightEnabled(true);

		_firstFlameSet = CreateFlameSet();
		_secondFlameSet = CreateFlameSet();

		// Assign a unique, random time offset to each flame set.
		_firstFlameSet->setTimeOffset(static_cast<float>(_random->NextDouble()) * 1000.0f);
		_secondFlameSet->setTimeOffset(static_cast<float>(_random->NextDouble()) * 1000.0f);
	}

	DungeonGateObject::FlameSet *DungeonGateObject::CreateFlameSet()
	{
		auto flameSet = new FlameSet();

		flameSet->getLight()->setOwner(this);

		for (int i = 0; i < FLAME_COUNT; i++)
		{
			auto topFlame = new FireHik01Effect();
			auto middleFlame = new FireHik02Effect();
			auto baseFlame = new FireHik03Effect();

			getChildren()->Add(topFlame);
			getChildren()->Add(middleFlame);
			getChildren()->Add(baseFlame);

			flameSet->getTopFlames().push_back(topFlame);
			flameSet->getMiddleFlames().push_back(middleFlame);
			flameSet->getBaseFlames().push_back(baseFlame);

			flameSet->getIndividualWindTimes().push_back(static_cast<float>(_random->NextDouble()) * MathHelper::TwoPi);
			flameSet->getIndividualWindStrengths().push_back(static_cast<float>(_random->NextDouble()) * MAX_WIND_STRENGTH);
			flameSet->getScaleOffsets().push_back(static_cast<float>(_random->NextDouble()) * MathHelper::TwoPi);

//C# TO C++ CONVERTER TODO TASK: A 'delete baseFlame' statement was not added since baseFlame was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete middleFlame' statement was not added since middleFlame was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete topFlame' statement was not added since topFlame was passed to a method or constructor. Handle memory management manually.
		}

//C# TO C++ CONVERTER TODO TASK: A 'delete flameSet' statement was not added since flameSet was used in a 'return' or 'throw' statement.
		return flameSet;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *DungeonGateObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Object1/DoungeonGate01.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		// Add the dynamic lights to the world when the object is loaded.
		if (getWorld() != nullptr)
		{
			getWorld()->getTerrain()->AddDynamicLight(_firstFlameSet->getLight());
			getWorld()->getTerrain()->AddDynamicLight(_secondFlameSet->getLight());
		}
	}

	void DungeonGateObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		if (getType() == 55)
		{
			auto time = static_cast<float>(gameTime->TotalGameTime.TotalSeconds);

			_firstFlameSet->setBasePosition(getBoneTransform()[4]->Translation);
			_secondFlameSet->setBasePosition(getBoneTransform()[1]->Translation);

			// Use the unique time offset for each flame set.
			UpdateFlameSet(_firstFlameSet, time + _firstFlameSet->getTimeOffset());
			UpdateFlameSet(_secondFlameSet, time + _secondFlameSet->getTimeOffset());
		}
	}

	void DungeonGateObject::UpdateFlameSet(FlameSet *flameSet, float time)
	{
		UpdateIndividualWindEffects(flameSet, time);
		auto baseLuminosity = CalculateBaseLuminosity(time);

		UpdateDynamicLight(flameSet, baseLuminosity);
		UpdateFireEffects(flameSet, time, baseLuminosity);
	}

	void DungeonGateObject::UpdateDynamicLight(FlameSet *set, float intensity)
	{
		set->getLight()->setPosition(GetFlameSetLightPosition(set));
		set->getLight()->setIntensity(intensity);
	}

	Vector3 *DungeonGateObject::GetFlameSetLightPosition(FlameSet *set)
	{
		Vector3 *sum = Vector3::Zero;
		int count = 0;

		AccumulateFlamePositions(set->getBaseFlames(), sum, count);
		AccumulateFlamePositions(set->getMiddleFlames(), sum, count);
		AccumulateFlamePositions(set->getTopFlames(), sum, count);

		if (count > 0)
		{
			return sum / count;
		}

		Vector3 *fallbackLocal = set->getBasePosition() + new Vector3(0.0f, -5.0f, _baseHeight);
		return Vector3::Transform(fallbackLocal, getWorldPosition());
	}

	void DungeonGateObject::UpdateIndividualWindEffects(FlameSet *flameSet, float time)
	{
		for (int i = 0; i < FLAME_COUNT; i++)
		{
			flameSet->getIndividualWindTimes()[i] += WIND_CHANGE_SPEED * 0.016f * (1 + static_cast<float>(_random->NextDouble()) * 0.2f);
			flameSet->getIndividualWindStrengths()[i] = CalculateIndividualWindStrength(flameSet, i, time);
		}
	}

	float DungeonGateObject::CalculateIndividualWindStrength(FlameSet *flameSet, int index, float time)
	{
		float baseWind = static_cast<float>(std::sin(flameSet->getIndividualWindTimes()[index]));
		float randomOffset = static_cast<float>(std::sin(time * (1.5f + index * 0.2f)));
		return (baseWind * 0.7f + randomOffset * 0.3f) * MAX_WIND_STRENGTH;
	}

	float DungeonGateObject::CalculateBaseLuminosity(float time)
	{
		return 0.9f + static_cast<float>(std::sin(time * 1.8f)) * 0.15f + static_cast<float>(std::sin(time * 3.7f)) * 0.08f;
	}

	Vector3 *DungeonGateObject::CalculateIndividualFlameOffset(FlameSet *flameSet, int index, float time, float baseFrequency, float amplitude)
	{
		float individualPhase = flameSet->getIndividualWindTimes()[index];
		auto windOffset = flameSet->getIndividualWindStrengths()[index] * new Vector3(1.0f, 0.4f, 0.0f);

		return new Vector3(static_cast<float>(std::sin(time * baseFrequency + individualPhase)) * amplitude * (0.8f + static_cast<float>(_random->NextDouble()) * 0.4f), static_cast<float>(std::cos(time * baseFrequency * 0.9f + individualPhase)) * amplitude * (0.7f + static_cast<float>(_random->NextDouble()) * 0.3f), static_cast<float>(std::sin(time * (baseFrequency * 1.1f) + individualPhase)) * (amplitude * 0.4f)) + windOffset;
	}

	void DungeonGateObject::UpdateFireEffects(FlameSet *flameSet, float time, float baseLuminosity)
	{
		auto turbulence = CalculateTurbulence(time);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
