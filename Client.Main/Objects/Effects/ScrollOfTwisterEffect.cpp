//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollOfTwisterEffect.h"
#include "../WalkerObject.h"
#include "../../Constants.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

const std::wstring ScrollOfTwisterEffect::StormBaseName = L"Storm";
const std::wstring ScrollOfTwisterEffect::DefaultStormPath = L"Skill/Storm01.bmd";
const std::wstring ScrollOfTwisterEffect::SmokeTexturePath = L"Effect/smoke02.tga";
const std::wstring ScrollOfTwisterEffect::ThunderTexturePath = L"Effect/JointThunder01.OZJ";
const std::wstring ScrollOfTwisterEffect::StoneBaseName = L"Stone";
const std::wstring ScrollOfTwisterEffect::SoundTwister = L"Sound/sTornado.wav";

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfTwisterEffect(WalkerObject caster, Vector3 center, System.Nullable<Vector3> targetPosition = null)
	ScrollOfTwisterEffect::ScrollOfTwisterEffect(WalkerObject *caster, Vector3 *center, std::optional<Vector3*> &targetPosition) : _caster((caster != nullptr) ? caster : throw std::invalid_argument("caster")), _targetPosition(targetPosition), _darkLight(new DynamicLight();
		_darkLight->setOwner(this);
		Vector3 tempVar(-0.35f, -0.25f, -0.2f);
		_darkLight->setColor(&tempVar);
		_darkLight->setRadius(320.0f);
		_darkLight->setIntensity(0.7f))
		{
		_center = center;

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar2(new Vector3(-450.0f, -450.0f, -120.0f), new Vector3(450.0f, 450.0f, ThunderHeight + 200.0f));
		setBoundingBoxLocal(&tempVar2);

		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ScrollOfTwisterEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ResolvePaths();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(SmokeTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(ThunderTexturePath);

		_spriteBatch = GraphicsManager::getInstance()->getSprite();
		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(SmokeTexturePath);
		_smokeTexture = (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar2 = TextureLoader.getInstance().GetTexture2D(ThunderTexturePath);
		_thunderTexture = (tempVar2 != nullptr) ? tempVar2 : GraphicsManager::getInstance()->getPixel();
		_texturesLoaded = true;

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightAdded)
		{
			getWorld()->getTerrain()->AddDynamicLight(_darkLight);
			_lightAdded = true;
		}
	}

	void ScrollOfTwisterEffect::Update(GameTime *gameTime)
	{
		EffectObject::Update(gameTime);

		if (getStatus() == GameControlStatus::NonInitialized)
		{
			_ = Load();
		}

		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		if (_caster->getStatus() == GameControlStatus::Disposed || _caster->getWorld() == nullptr)
		{
			RemoveSelf();
			return;
		}

		if (!_initialized)
		{
			InitializeEffect();
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		float factor = FPSCounter::getInstance()->getFpsAnimationFactor();
		_time += dt;

		_center += _moveDirection * (MoveSpeed * dt);
		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr)
		{
			float groundZ = getWorld()->getTerrain()->RequestTerrainHeight(_center->X, _center->Y);
			_center = new Vector3(_center->X, _center->Y, groundZ + ImpactZOffset);
		}
		setPosition(_center);

		UpdateSmoke(dt);
		UpdateBolts(factor);
		UpdateDynamicLight();
		UpdateDamage(factor);

		TrySpawnSmoke(dt);
		TrySpawnThunder();
		TrySpawnStone();

		_lifeFrames -= factor;
		if (_lifeFrames <= 0.0f)
		{
			RemoveSelf();
		}

		if (_storm != nullptr)
		{
			_storm->setPosition(_center);
			Vector3 tempVar(_storm->getAngle()->X, _storm->getAngle()->Y, _storm->getAngle()->Z + StormSpinSpeed * dt);
			_storm->setAngle(&tempVar);
		}
	}

	void ScrollOfTwisterEffect::Draw(GameTime *gameTime)
	{
		EffectObject::Draw(gameTime);

		if (!_texturesLoaded || _spriteBatch == nullptr || !getVisible())
		{
			return;
		}

		if (!SpriteBatchScope::getBatchIsBegun())
		{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(_spriteBatch, SpriteSortMode.Deferred, BlendState.NonPremultiplied, SamplerState.LinearClamp, DepthState))
			{
				SpriteBatchScope tempVar = SpriteBatchScope(_spriteBatch, SpriteSortMode::Deferred, getBlendState()->NonPremultiplied, SamplerState::LinearClamp, getDepthState());
				DrawSmoke();
			}
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(_spriteBatch, SpriteSortMode.Deferred, BlendState.Additive, SamplerState.LinearClamp, DepthState))
			{
				SpriteBatchScope tempVar2 = SpriteBatchScope(_spriteBatch, SpriteSortMode::Deferred, getBlendState()->Additive, SamplerState::LinearClamp, getDepthState());
				DrawBolts();
			}
		}
		else
		{
			DrawSmoke();
			DrawBolts();
		}
	}

	void ScrollOfTwisterEffect::InitializeEffect()
	{
		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr)
		{
			float groundZ = getWorld()->getTerrain()->RequestTerrainHeight(_center->X, _center->Y);
			_center = new Vector3(_center->X, _center->Y, groundZ + ImpactZOffset);
		}

		setPosition(_center);
		_moveDirection = ResolveMoveDirection();
		_castTileX = static_cast<unsigned char>(Math::Clamp(static_cast<int>(_center->X / Constants::TERRAIN_SCALE), 0, Constants::TERRAIN_SIZE - 1));
		_castTileY = static_cast<unsigned char>(Math::Clamp(static_cast<int>(_center->Y / Constants::TERRAIN_SCALE), 0, Constants::TERRAIN_SIZE - 1));

		if (!_soundPlayed)
		{
			SoundController::getInstance()->PlayBuffer(SoundTwister);
			_soundPlayed = true;
		}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
