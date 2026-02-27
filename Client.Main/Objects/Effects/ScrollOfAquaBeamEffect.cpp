//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollOfAquaBeamEffect.h"
#include "../WalkerObject.h"
#include "../../Constants.h"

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

const std::wstring ScrollOfAquaBeamEffect::BeamTexturePath = L"Effect/Spark03.OZJ";
const std::wstring ScrollOfAquaBeamEffect::SoundAquaBeam = L"Sound/sAquaFlash.wav";
Vector3 *const ScrollOfAquaBeamEffect::SpawnOffset = new Vector3(-20.0f, -90.0f, 100.0f);

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfAquaBeamEffect(WalkerObject caster, System.Nullable<Vector3> targetPosition = null)
	ScrollOfAquaBeamEffect::ScrollOfAquaBeamEffect(WalkerObject *caster, std::optional<Vector3*> &targetPosition) : _caster((caster != nullptr) ? caster : throw std::invalid_argument("caster")), _targetPosition(targetPosition), _beamLight(new DynamicLight();
		_beamLight->setOwner(this);
		Vector3 tempVar(0.5f, 0.7f, 1.0f);
		_beamLight->setColor(&tempVar);
		_beamLight->setRadius(320.0f);
		_beamLight->setIntensity(1.1f))
		{

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar2(new Vector3(-1200.0f, -1200.0f, -120.0f), new Vector3(1200.0f, 1200.0f, 220.0f));
		setBoundingBoxLocal(&tempVar2);

		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ScrollOfAquaBeamEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(BeamTexturePath);

		_spriteBatch = GraphicsManager::getInstance()->getSprite();
		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(BeamTexturePath);
		_beamTexture = (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightAdded)
		{
			getWorld()->getTerrain()->AddDynamicLight(_beamLight);
			_lightAdded = true;
		}
	}

	void ScrollOfAquaBeamEffect::Update(GameTime *gameTime)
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
			InitializeBeam();
		}

		_time += static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_lifeFrames -= FPSCounter::getInstance()->getFpsAnimationFactor();

		if (_lifeFrames <= 0.0f)
		{
			RemoveSelf();
			return;
		}

		UpdateDynamicLight();
	}

	void ScrollOfAquaBeamEffect::Draw(GameTime *gameTime)
	{
		EffectObject::Draw(gameTime);

		if (!getVisible() || _beamTexture == nullptr || _spriteBatch == nullptr)
		{
			return;
		}

		if (!SpriteBatchScope::getBatchIsBegun())
		{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(_spriteBatch, SpriteSortMode.Deferred, BlendState, SamplerState.LinearClamp, DepthState))
			{
				SpriteBatchScope tempVar = SpriteBatchScope(_spriteBatch, SpriteSortMode::Deferred, getBlendState(), SamplerState::LinearClamp, getDepthState());
				DrawBeam();
			}
		}
		else
		{
			DrawBeam();
		}
	}

	void ScrollOfAquaBeamEffect::InitializeBeam()
	{
		Vector3 *casterPos = _caster->getWorldPosition()->Translation;
		Vector3 *forward = GetForwardDirection(casterPos);
		float angle = MathF::Atan2(forward->X, -forward->Y);

		float sin = MathF::Sin(angle);
		float cos = MathF::Cos(angle);

		Vector3 *rotatedOffset = new Vector3(SpawnOffset->X * cos - SpawnOffset->Y * sin, SpawnOffset->X * sin + SpawnOffset->Y * cos, SpawnOffset->Z);

		_startPosition = casterPos + rotatedOffset;
		_directionStep = forward * SegmentStep;
		setPosition(_startPosition);

		if (!_soundPlayed)
		{
			SoundController::getInstance()->PlayBuffer(SoundAquaBeam);
			_soundPlayed = true;
		}

		_initialized = true;

		delete rotatedOffset;
	}

	Vector3 *ScrollOfAquaBeamEffect::GetForwardDirection(Vector3 *casterPos)
	{
		Vector3 *forward;

		if (_targetPosition)
		{
			Vector3 *delta = _targetPosition.value() - casterPos;
			delta->Z = 0.0f;
			if (delta->LengthSquared() > 0.0001f)
			{
				forward = Vector3::Normalize(delta);
			}
			else
			{
				forward = new Vector3(MathF::Sin(_caster->getAngle()->Z), -MathF::Cos(_caster->getAngle()->Z), 0.0f);
			}
		}
		else
		{
			forward = new Vector3(MathF::Sin(_caster->getAngle()->Z), -MathF::Cos(_caster->getAngle()->Z), 0.0f);
		}

//C# TO C++ CONVERTER TODO TASK: A 'delete forward' statement was not added since forward was used in a 'return' or 'throw' statement.
		return forward;
	}

	void ScrollOfAquaBeamEffect::UpdateDynamicLight()
	{
		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() == nullptr)
		{
			return;
		}

		float pulse = 0.9f + 0.1f * MathF::Sin(_time * 12.0f);
		_beamLight->setPosition(_startPosition + _directionStep * (BeamSegments * 0.5f));
		_beamLight->setIntensity(1.1f * pulse);
	}

	void ScrollOfAquaBeamEffect::DrawBeam()
	{
		float pulse = 0.92f + 0.08f * MathF::Sin(_time * 18.0f);
		Color *color = new Color(0.5f, 0.7f, 1.0f) * pulse;

		Vector3 *pos = _startPosition;
		for (int i = 0; i < BeamSegments; i++)
		{
			DrawSprite(_beamTexture, pos, color, 0.0f, BeamScale);
			pos += _directionStep;
		}

//C# TO C++ CONVERTER TODO TASK: A 'delete color' statement was not added since color was passed to a method or constructor. Handle memory management manually.
	}

	void ScrollOfAquaBeamEffect::DrawSprite(Texture2D *texture, Vector3 *worldPos, Color *color, float rotation, float scale)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
