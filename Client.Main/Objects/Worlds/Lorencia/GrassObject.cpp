#include "GrassObject.h"
#include "../../../Constants.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{

	GrassObject::GrassObject() : _random(new Random(GetHashCode()))
	{
		setLightEnabled(true);
		_windOffset = new Vector2(static_cast<float>(_random->NextDouble()) * MathHelper::TwoPi, static_cast<float>(_random->NextDouble()) * MathHelper::TwoPi);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *GrassObject::Load()
	{
		auto idx = std::to_wstring(getType() - static_cast<unsigned short>(ModelType::Grass01) + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object1/Grass{0}.bmd", idx)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		// Calculate model height and terrain height
		_modelHeight = (getBoundingBoxLocal()->Max.Z - getBoundingBoxLocal()->Min.Z) * getTotalScale();
		float terrainHeight = getWorld()->getTerrain()->RequestTerrainHeight(getPosition()->X, getPosition()->Y);

		if (getPosition()->Z < terrainHeight)
		{
			return;
		}

		// Adjust position based on model type and terrain
		if (getType() == 25)
		{
			// For these types, ensure they're properly grounded with slight elevation
			float baseHeight = terrainHeight + TERRAIN_OFFSET;
			Vector3 tempVar(getPosition()->X, getPosition()->Y, baseHeight);
			setPosition(&tempVar);
		}
		else if (getType() == 24 || getType() == 23 || getType() == 22)
		{
			Vector3 tempVar2(getPosition()->X, getPosition()->Y - 80.0f, terrainHeight + TERRAIN_OFFSET);
			setPosition(&tempVar2);
		}
		else
		{
			Vector3 tempVar3(getPosition()->X, getPosition()->Y, getPosition()->Z + TERRAIN_OFFSET);
			setPosition(&tempVar3);
		}

		// Additional height adjustment for ground cover types
		if (IsGroundCoverType())
		{
			AdjustGroundCoverHeight(terrainHeight);
		}
	}

	bool GrassObject::IsGroundCoverType()
	{
		return getType() == 22 || getType() == 23 || getType() == 24 || getType() == 25;
	}

	void GrassObject::AdjustGroundCoverHeight(float terrainHeight)
	{
		// For ground cover, we want to ensure it follows terrain contours
		// Calculate the actual bottom point of the model in world space
		float modelBottom = getPosition()->Z - (_modelHeight * 0.5f); // Assuming model origin is at center

		// If the model bottom is below terrain, raise it
		if (modelBottom < terrainHeight)
		{
			float adjustment = terrainHeight - modelBottom + TERRAIN_OFFSET;
			Vector3 tempVar(getPosition()->X, getPosition()->Y, getPosition()->Z + adjustment);
			setPosition(&tempVar);
		}
	}

	void GrassObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_windTime += deltaTime * WIND_WAVE_SPEED;

		if (gameTime->TotalGameTime.TotalMilliseconds - _lastWindUpdate >= WIND_UPDATE_INTERVAL)
		{
			_lastWindUpdate = static_cast<float>(gameTime->TotalGameTime.TotalMilliseconds);
			UpdateWindTarget(deltaTime);
		}

		float smoothFactor = deltaTime * WIND_SMOOTH_SPEED;
		_currentAngleX = MathHelper::Lerp(_currentAngleX, _targetAngleX, smoothFactor);
		_currentAngleZ = MathHelper::Lerp(_currentAngleZ, _targetAngleZ, smoothFactor);

		ApplyWindEffect();
	}

	void GrassObject::UpdateWindTarget(float deltaTime)
	{
		auto worldControl = getWorld();
		if (worldControl == nullptr ? nullptr : worldControl->Terrain == nullptr)
		{
			return;
		}

		int terrainX = static_cast<int>(getPosition()->X / Constants::TERRAIN_SCALE);
		int terrainY = static_cast<int>(getPosition()->Y / Constants::TERRAIN_SCALE);

		float baseWind = worldControl->Terrain.GetWindValue(terrainX, terrainY) * BASE_WIND_INTENSITY;
		float windDirection = _windTime * 0.5f;

		float waveX = MathF::Sin(_windTime + _windOffset->X);
		float waveZ = MathF::Sin(_windTime + _windOffset->Y + MathF::PI * 0.25f);

		float randomX = (static_cast<float>(_random->NextDouble()) * 2 - 1) * RANDOM_INTENSITY * deltaTime;
		float randomZ = (static_cast<float>(_random->NextDouble()) * 2 - 1) * RANDOM_INTENSITY * deltaTime;

		_targetAngleX = (baseWind * MathF::Cos(windDirection) + waveX * BASE_WIND_INTENSITY + randomX) * HEIGHT_INFLUENCE;
		_targetAngleZ = (baseWind * MathF::Sin(windDirection) + waveZ * BASE_WIND_INTENSITY + randomZ) * HEIGHT_INFLUENCE;

		_targetAngleX = MathHelper::Clamp(_targetAngleX, -MAX_ANGLE, MAX_ANGLE);
		_targetAngleZ = MathHelper::Clamp(_targetAngleZ, -MAX_ANGLE, MAX_ANGLE);
	}

	void GrassObject::ApplyWindEffect()
	{
		auto position = getPosition();
		float effectiveHeight = _modelHeight * getScale();

		Matrix *finalTransform = Matrix::Identity;
		constexpr int sections = 5;

		for (int i = 0; i < sections; i++)
		{
			float heightFactor = static_cast<float>(i) / (sections - 1);
			float sectionInfluence = MathF::Pow(heightFactor, HEIGHT_GRADIENT);

			float sectionAngleX = _currentAngleX * sectionInfluence;
			float sectionAngleZ = _currentAngleZ * sectionInfluence;

			Matrix *sectionTransform = Matrix::CreateScale(getScale()) * Matrix::CreateRotationX(sectionAngleX) * Matrix::CreateRotationZ(sectionAngleZ);

			float sectionHeight = effectiveHeight * heightFactor;
			Vector3 tempVar(position->X, position->Y + sectionHeight, position->Z);
			sectionTransform *= Matrix::CreateTranslation(&tempVar);

			float blendFactor = (i == sections - 1) ? 1.0f : (1.0f / (sections - i));
			finalTransform = Matrix::Lerp(finalTransform, sectionTransform, blendFactor);
		}

		if (getParent() != nullptr)
		{
			finalTransform *= getParent()->getWorldPosition();
		}

		setWorldPosition(finalTransform);
	}

	void GrassObject::RecalculateWorldPosition()
	{
		ModelObject::RecalculateWorldPosition();
	}

	void GrassObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
