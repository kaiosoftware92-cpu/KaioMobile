//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollOfEvilSpiritEffect.h"
#include "../WalkerObject.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

const std::wstring ScrollOfEvilSpiritEffect::JointSpiritTexturePath = L"Effect/JointSpirit01.jpg";
const std::wstring ScrollOfEvilSpiritEffect::SoundEvil = L"Sound/sEvil.wav";
BlendState *const ScrollOfEvilSpiritEffect::SubtractiveBlend = new BlendState {ColorSourceBlend = Blend->SourceAlpha, ColorDestinationBlend = Blend->One, ColorBlendFunction = BlendFunction::ReverseSubtract, AlphaSourceBlend = Blend->SourceAlpha, AlphaDestinationBlend = Blend->One, AlphaBlendFunction = BlendFunction::ReverseSubtract};

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfEvilSpiritEffect(WalkerObject caster, float targetAngle)
	ScrollOfEvilSpiritEffect::ScrollOfEvilSpiritEffect(WalkerObject *caster, float targetAngle) : _caster((caster != nullptr) ? caster : throw std::invalid_argument("caster"))
	{

		setPosition(caster->getWorldPosition()->Translation);

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar(new Vector3(-600.0f, -600.0f, -150.0f), new Vector3(600.0f, 600.0f, 350.0f));
		setBoundingBoxLocal(&tempVar);

		// Pre-allocate vertex/index buffers
		// Each spirit has MaxTails segments, each segment has 2 quads (4 verts each) = 8 verts per segment
		// Total: SpiritCount*2 spirits * MaxTails segments * 8 verts = lots
		int maxSpirits = SpiritCount * 2;
		int maxQuads = maxSpirits * MaxTails * 2; // 2 quads per segment (cross shape)
		_vertices = std::vector<VertexPositionColorTexture*>(maxQuads * 4);
		_indices = std::vector<short>(maxQuads * 6);

		// Pre-build indices
		for (int i = 0; i < maxQuads; i++)
		{
			int vi = i * 4;
			int ii = i * 6;
			_indices[ii + 0] = static_cast<short>(vi + 0);
			_indices[ii + 1] = static_cast<short>(vi + 1);
			_indices[ii + 2] = static_cast<short>(vi + 2);
			_indices[ii + 3] = static_cast<short>(vi + 0);
			_indices[ii + 4] = static_cast<short>(vi + 2);
			_indices[ii + 5] = static_cast<short>(vi + 3);
		}
	}

	void ScrollOfEvilSpiritEffect::InitializeSpirits()
	{
		if (_initialized)
		{
			return;
		}

		_initialized = true;
		_spiritCount = 0;

		Vector3 *casterPos = _caster->getWorldPosition()->Translation;
		Vector3 *startPos = casterPos + new Vector3(0, 0, InitialZOffset);

		for (int i = 0; i < SpiritCount; i++)
		{
			float angleOffset = i * 90.0f;

			// Main bolt (larger scale)
			SpiritBolt tempVar = SpiritBolt();
			tempVar.Position = startPos;
			tempVar.Angle = new Vector3(0.0f, 0.0f, angleOffset);
			tempVar.Direction = Vector3::Zero;
			tempVar.Tails = std::vector<TailVertex>(MaxTails + 1);
			tempVar.NumTails = 0;
			tempVar.LifeTime = LifeTimeFrames;
			tempVar.Scale = MainSpiritScale;
			_spirits[_spiritCount++] = tempVar;

			// Visual bolt (smaller scale)
			SpiritBolt tempVar2 = SpiritBolt();
			tempVar2.Position = startPos;
			tempVar2.Angle = new Vector3(0.0f, 0.0f, angleOffset);
			tempVar2.Direction = Vector3::Zero;
			tempVar2.Tails = std::vector<TailVertex>(MaxTails + 1);
			tempVar2.NumTails = 0;
			tempVar2.LifeTime = LifeTimeFrames;
			tempVar2.Scale = VisualSpiritScale;
			_spirits[_spiritCount++] = tempVar2;

			// Create dark light for this main spirit
			DynamicLight *tempVar3 = new DynamicLight();
			tempVar3->setOwner(this);
			tempVar3->setPosition(startPos);
			Vector3 tempVar4(-1.0f, -1.0f, -1.0f);
			tempVar3->setColor(&tempVar4);
			tempVar3->setRadius(DarkLightRadius);
			tempVar3->setIntensity(DarkLightIntensity);
			_darkLights[i] = tempVar3;

			delete tempVar3;
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ScrollOfEvilSpiritEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(JointSpiritTexturePath);
		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(JointSpiritTexturePath);
		_spiritTexture = std::make_optional((tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel());

		BasicEffect tempVar2(getGraphicsDevice());
		_effect = std::make_optional(&tempVar2);
		_effect.TextureEnabled = true;
		_effect.VertexColorEnabled = true;
		_effect.LightingEnabled = false;

		// Add dark lights to terrain
		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightsAdded && _initialized)
		{
			for (int i = 0; i < SpiritCount; i++)
			{
				if (_darkLights[i] != nullptr)
				{
					getWorld()->getTerrain()->AddDynamicLight(_darkLights[i]);
				}
			}
			_lightsAdded = true;
		}
	}

	void ScrollOfEvilSpiritEffect::RemoveDarkLights()
	{
		if (!_lightsAdded || getWorld() == nullptr ? nullptr : getWorld()->getTerrain() == nullptr)
		{
			return;
		}

		for (int i = 0; i < SpiritCount; i++)
		{
			if (_darkLights[i] != nullptr)
			{
				getWorld()->getTerrain()->RemoveDynamicLight(_darkLights[i]);
			}
		}
		_lightsAdded = false;
	}

	void ScrollOfEvilSpiritEffect::Update(GameTime *gameTime)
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

		if (!_initialized)
		{
			InitializeSpirits();
		}

		// Add lights after spirits are initialized
		if (_initialized && !_lightsAdded && getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr)
		{
			for (int i = 0; i < SpiritCount; i++)
			{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
