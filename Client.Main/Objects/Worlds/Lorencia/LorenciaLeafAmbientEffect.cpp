//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "LorenciaLeafAmbientEffect.h"
#include "../../../Models/GameControlStatus.h"
#include "../../../MuGame.h"

using namespace Client::Main::Configuration;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{

	LorenciaLeafAmbientEffect::LorenciaLeafAmbientEffect(WalkableWorldControl *world, LorenciaLeafEffectSettings *settings) : _spawnOffsetX(MathF::Max(0.0f, settings->getSpawnPaddingX())), _spawnOffsetBack(MathF::Max(0.0f, settings->getSpawnPaddingBack())), _spawnOffsetForward(MathF::Max(0.0f, settings->getSpawnPaddingForward())), _spawnHeightMin(MathF::Max(0.0f, settings->getSpawnHeightMin())), _spawnHeightMax(MathF::Max(_spawnHeightMin + 1.0f, settings->getSpawnHeightMax())), _world(world), _spawnRate(MathF::Max(0.0f, settings->getSpawnRate())), _maxParticles(std::max(1, settings->getMaxParticles())), _minLifetime(minLifetime), _maxLifetime(maxLifetime), _fadeInDuration(MathF::Max(0.0f, settings->getFadeInDuration())), _fadeOutDuration(MathF::Max(0.0f, settings->getFadeOutDuration())), _minHorizontalSpeed(MathF::Max(0.0f, MathF::Min(settings->getMinHorizontalSpeed(), settings->getMaxHorizontalSpeed()))), _maxHorizontalSpeed(MathF::Max(_minHorizontalSpeed + 0.01f, MathF::Max(settings->getMinHorizontalSpeed(), settings->getMaxHorizontalSpeed()))), _verticalSpeedRange(MathF::Max(0.0f, settings->getVerticalSpeedRange())), _driftStrength(MathF::Max(0.0f, settings->getDriftStrength())), _maxDistanceSq(distance * distance), _baseScale(MathF::Max(4.0f, settings->getBaseScale())), _scaleVariance(MathF::Max(0.0f, settings->getScaleVariance())), _tiltStrength(MathF::Max(0.0f, settings->getTiltStrength())), _swayStrength(MathF::Max(0.0f, settings->getSwayStrength())), _windDirection(windDirection), _windVariance(MathHelper::Clamp(settings->getWindVariance(), 0.0f, 2.0f)), _windAlignment(MathHelper::Clamp(settings->getWindAlignment(), 0.0f, 5.0f)), _windSpeedMultiplier(MathF::Max(0.05f, settings->getWindSpeedMultiplier())), _upwindSpawnDistance(MathF::Max(0.0f, settings->getUpwindSpawnDistance())), _initialFillRatio(MathHelper::Clamp(settings->getInitialFillRatio(), 0.0f, 1.0f)), _texturePath(settings->getTexturePath();
_texturePath = texturePaths != nullptr && texturePaths->Length > 0 ? texturePaths[0] : (tempVar != nullptr) ? tempVar : L"World1/leaf01.tga")
{

		float minLifetime = MathF::Max(0.5f, settings->getMinLifetime());
		float maxLifetime = MathF::Max(minLifetime, settings->getMaxLifetime());

		float distance = MathF::Max(100.0f, settings->getMaxDistance());

		auto texturePaths = settings->getTexturePaths();


		auto windDirection = new Vector2(settings->getWindDirectionX(), settings->getWindDirectionY());
		if (!float::IsFinite(windDirection->X) || !float::IsFinite(windDirection->Y) || windDirection->LengthSquared() < 0.0001f)
		{
			windDirection = new Vector2(6.0f, 14.0f);
		}
		windDirection->Normalize();

		setIsTransparent(true);
		float bboxHorizontal = _spawnOffsetX + _upwindSpawnDistance;
		float bboxBack = _spawnOffsetBack + _upwindSpawnDistance;
		float bboxForward = _spawnOffsetForward + _upwindSpawnDistance;
		BoundingBox tempVar2(new Vector3(-bboxHorizontal, -bboxBack, -(_spawnHeightMin + 200.0f)), new Vector3(bboxHorizontal, bboxForward, _spawnHeightMax + 200.0f));
		setBoundingBoxLocal(&tempVar2);

		delete windDirection;
}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async override Task LoadContent()
	Task *LorenciaLeafAmbientEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await TextureLoader::getInstance()->Prepare(_texturePath);
		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(_texturePath);
		_texture = (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();

		_vertices = std::vector<VertexPositionColorTexture*>(_maxParticles * 4);
		_indices = std::vector<short>(_maxParticles * 6);

		for (int i = 0; i < _maxParticles; i++)
		{
			int v = i * 4;
			int idx = i * 6;
			_indices[idx] = static_cast<short>(v);
			_indices[idx + 1] = static_cast<short>(v + 1);
			_indices[idx + 2] = static_cast<short>(v + 2);
			_indices[idx + 3] = static_cast<short>(v);
			_indices[idx + 4] = static_cast<short>(v + 2);
			_indices[idx + 5] = static_cast<short>(v + 3);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();
	}

	void LorenciaLeafAmbientEffect::Update(GameTime *gameTime)
	{
		auto walker = _world == nullptr ? nullptr : _world->getWalker();
		if (walker != nullptr)
		{
			setPosition(walker->getPosition());
		}

		EffectObject::Update(gameTime);
		if (getStatus() != Client::Main::Models::GameControlStatus::Ready || walker == nullptr)
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		if (dt <= 0.0f)
		{
			return;
		}

		_time += dt;
		Vector3 *heroPosition = walker->getPosition();

		if (_needsInitialFill)
		{
			PrefillParticles(heroPosition);
		}

		for (int i = _particles.size() - 1; i >= 0; i--)
		{
			auto particle = _particles[i];
			particle.Age += dt;

			if (particle.Age >= particle.Lifetime)
			{
				RemoveParticle(i);
				continue;
			}

			Vector3 *randomDrift = new Vector3(RandomRange(-1.0f, 1.0f) * (_driftStrength * 0.35f), RandomRange(-1.0f, 1.0f) * (_driftStrength * 0.35f), RandomRange(-0.5f, 0.5f) * (_driftStrength * 0.6f));
			particle.Velocity += randomDrift * dt;

			Vector2 *currentHorizontal = new Vector2(particle.Velocity->X, particle.Velocity->Y);
			Vector2 *preferredDirection = NormalizeSafe(particle.PreferredDirection, _windDirection);
			Vector2 *targetHorizontal = preferredDirection * particle.BaseSpeed;
			float alignFactor = MathHelper::Clamp(_windAlignment * dt, 0.0f, 1.0f);
			currentHorizontal = Vector2::Lerp(currentHorizontal, targetHorizontal, alignFactor);

			float currentSpeed = currentHorizontal->Length();
			float maxAllowedSpeed = _maxHorizontalSpeed * _windSpeedMultiplier;
			if (currentSpeed > maxAllowedSpeed && currentSpeed > 0.0f)
			{
				currentHorizontal *= maxAllowedSpeed / currentSpeed;
			}

			particle.Velocity->X = currentHorizontal->X;
			particle.Velocity->Y = currentHorizontal->Y;

			if (_windVariance > 0.0f)
			{
				Vector2 *noise = new Vector2(RandomRange(-1.0f, 1.0f), RandomRange(-1.0f, 1.0f)) * (_windVariance * 0.05f);
				preferredDirection = NormalizeSafe(preferredDirection + noise, preferredDirection);

//C# TO C++ CONVERTER TODO TASK: A 'delete noise' statement was not added since noise was passed to a method or constructor. Handle memory management manually.
			}

			float dirAlign = MathHelper::Clamp(_windAlignment * dt * 0.4f, 0.0f, 1.0f);
			Vector2 *globalAlign = NormalizeSafe(Vector2::Lerp(preferredDirection, _windDirection, dirAlign), _windDirection);
			particle.PreferredDirection = globalAlign;

			float verticalLimit = _verticalSpeedRange;
			if (verticalLimit > 0.0f)
			{
				particle.Velocity->Z = MathHelper::Clamp(particle.Velocity->Z, -verticalLimit, verticalLimit);
			}

			particle.Position += particle.Velocity * dt;

			if (_swayStrength > 0.0f)
			{
				float sway = MathF::Sin((_time * particle.SwaySpeed) + particle.SwayPhase);
				float lift = MathF::Cos((_time * particle.SwaySpeed * 0.7f) + particle.SwayPhase * 0.35f);
				particle.Position += new Vector3(sway * (_swayStrength * dt * 0.5f), sway * (_swayStrength * dt * 0.2f), lift * (_swayStrength * dt * 0.15f));
			}

			particle.RollAngle += particle.RollSpeed * dt;
			if (particle.RollAngle > MathF::Tau)
			{
				particle.RollAngle -= MathF::Tau;
			}
			else if (particle.RollAngle < 0.0f)
			{
				particle.RollAngle += MathF::Tau;
			}

			Vector2 *planarOffset = new Vector2(particle.Position->X - heroPosition->X, particle.Position->Y - heroPosition->Y);
			if (planarOffset->LengthSquared() > _maxDistanceSq)
			{
				RemoveParticle(i);

				delete planarOffset;
//C# TO C++ CONVERTER TODO TASK: A 'delete currentHorizontal' statement was not added since currentHorizontal was passed to a method or constructor. Handle memory management manually.
				delete randomDrift;
				continue;
			}

			_particles[i] = particle;


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
