//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollOfLightningEffect.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

const std::wstring ScrollOfLightningEffect::JointTexturePath = L"Effect/JointThunder01.OZJ";
const std::wstring ScrollOfLightningEffect::EnergyTexturePath = L"Effect/Thunder01.OZJ";
const std::wstring ScrollOfLightningEffect::FlarePath = L"Effect/flare.OZJ";
const std::wstring ScrollOfLightningEffect::SparkPath = L"Effect/Spark03.OZJ";

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfLightningEffect(System.Func<Vector3> sourceProvider, System.Func<Vector3> targetProvider, float durationSeconds = 0.6f)
	ScrollOfLightningEffect::ScrollOfLightningEffect(std::function<Vector3*()> sourceProvider, std::function<Vector3*()> targetProvider, float durationSeconds) : _sourceProvider((sourceProvider != nullptr) ? sourceProvider : throw std::invalid_argument("sourceProvider")), _targetProvider((targetProvider != nullptr) ? targetProvider : throw std::invalid_argument("targetProvider")), _duration(MathHelper::Clamp(durationSeconds, 0.1f, 3.0f))
	{

		_remaining = _duration;

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);
		BoundingBox tempVar(Vector3::Zero, Vector3::Zero);
		setBoundingBoxLocal(&tempVar);

		// Initialize zigzag offsets (first and last are 0 to hit source/target exactly)
		_zigzagOffsets[0] = 0.0f;
		for (int i = 1; i < MaxSegments; i++)
		{
			_zigzagOffsets[i] = static_cast<float>(MuGame::getRandom()->NextDouble() * 2.0 - 1.0);
		}
		_zigzagOffsets[MaxSegments] = 0.0f;

		// Initialize branches with LARGE angles
		for (int b = 0; b < MaxBranches; b++)
		{
			_branchOffsets[b] = std::vector<float>(8);
			_branchPath[b] = std::vector<Vector2*>(8);
			for (int i = 0; i < 8; i++)
			{
				_branchOffsets[b][i] = static_cast<float>(MuGame::getRandom()->NextDouble() * 2.0 - 1.0);
			}

			_branchStartSegment[b] = 2 + MuGame::getRandom()->Next(5);
			float baseAngle = 0.6f + static_cast<float>(MuGame::getRandom()->NextDouble()) * 0.6f;
			_branchAngle[b] = (b % 2 == 0 ? 1 : -1) * baseAngle;
			_branchActive[b] = true;
			_branchLengthRatio[b] = 0.35f + static_cast<float>(MuGame::getRandom()->NextDouble()) * 0.25f;
		}

		// Initialize dynamic lights
		_sourceLight = new DynamicLight();
		_sourceLight->setOwner(this);
		_sourceLight->setColor(_lightColor);
		_sourceLight->setRadius(350.0f);
		_sourceLight->setIntensity(1.5f);

		_targetLight = new DynamicLight();
		_targetLight->setOwner(this);
		_targetLight->setColor(_lightColor);
		_targetLight->setRadius(400.0f);
		_targetLight->setIntensity(1.8f);

		// Initialize sparks - bigger and longer lasting
		for (int i = 0; i < MaxSparks; i++)
		{
			InitSpark(i, true);
		}
	}

	void ScrollOfLightningEffect::InitSpark(int index, bool initial)
	{
		float rand = static_cast<float>(MuGame::getRandom()->NextDouble());
		// More sparks at target (impact point)
		_sparkType[index] = rand < 0.3f ? 0 : (rand < 0.5f ? 1 : 2);

		// Longer life for visibility
		float maxLife = 0.2f + static_cast<float>(MuGame::getRandom()->NextDouble()) * 0.15f;
		_sparkMaxLife[index] = maxLife;
		_sparkLife[index] = initial ? static_cast<float>(MuGame::getRandom()->NextDouble()) * maxLife : maxLife;

		// MUCH bigger sparks
		_sparkScale[index] = 0.6f + static_cast<float>(MuGame::getRandom()->NextDouble()) * 0.5f;
		_sparkRotation[index] = static_cast<float>(MuGame::getRandom()->NextDouble() * MathHelper::TwoPi);

		// Faster movement for dynamic feel
		float speed = 40.0f + static_cast<float>(MuGame::getRandom()->NextDouble()) * 60.0f;
		float angle = static_cast<float>(MuGame::getRandom()->NextDouble() * MathHelper::TwoPi);
		_sparkVelocities[index] = new Vector2(MathF::Cos(angle) * speed, MathF::Sin(angle) * speed);
		_sparkOffsets[index] = Vector2::Zero;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ScrollOfLightningEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(JointTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(EnergyTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(FlarePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(SparkPath);

		_spriteBatch = GraphicsManager::getInstance()->getSprite();
		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(JointTexturePath);
		_jointTexture = (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar2 = TextureLoader.getInstance().GetTexture2D(EnergyTexturePath);
		_energyTexture = (tempVar2 != nullptr) ? tempVar2 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar3 = TextureLoader.getInstance().GetTexture2D(FlarePath);
		_flareTexture = (tempVar3 != nullptr) ? tempVar3 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar4 = TextureLoader.getInstance().GetTexture2D(SparkPath);
		_sparkTexture = (tempVar4 != nullptr) ? tempVar4 : GraphicsManager::getInstance()->getPixel();

		// Add dynamic lights to terrain
		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightsAdded)
		{
			getWorld()->getTerrain()->AddDynamicLight(_sourceLight);
			getWorld()->getTerrain()->AddDynamicLight(_targetLight);
			_lightsAdded = true;
		}
	}

	void ScrollOfLightningEffect::Update(GameTime *gameTime)
	{
		if (getStatus() == GameControlStatus::NonInitialized)
		{
			_ = Load();
		}
		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_remaining -= dt;
		_time += dt;

		if (_remaining <= 0.0f)
		{
			getWorld() == nullptr ? nullptr : getWorld()->RemoveObject(this);
			delete this;
			return;
		}

		// Lock source position on first update
		if (!_sourceInitialized)
		{
			_lockedSource = _sourceProvider();
			_sourceInitialized = true;
		}

		_currentTarget = _targetProvider();
		UpdateBounds(_lockedSource, _currentTarget);

		// Corona rotation
		_sourceCoronaRotation += dt * 2.0f;
		_targetCoronaRotation -= dt * 2.5f;

		// Reshaping - bolt jumps to new zigzag pattern
		_reshapeTimer -= dt;
		if (_reshapeTimer <= 0.0f)
		{
			ReshapeBolt();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
