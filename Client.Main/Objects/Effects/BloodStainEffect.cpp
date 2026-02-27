//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BloodStainEffect.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

const std::vector<short> BloodStainEffect::QuadIndices = {0, 1, 2, 2, 1, 3};

	std::wstring BloodStainEffect::getTexturePath() const
	{
		return _texturePath;
	}

	BloodStainEffect::BloodStainEffect() : _texturePath(textures[rand::Next(textures->Length)])
	{
		std::vector<std::wstring> textures = {L"Effect/blood.tga", L"Effect/blood01.tga"};

		auto rand = Random::Shared;

		float scaleX = MathHelper::Lerp(0.75f, 1.35f, static_cast<float>(rand->NextDouble()));
		float scaleZ = MathHelper::Lerp(0.75f, 1.35f, static_cast<float>(rand->NextDouble()));

		float uvScaleX = MathHelper::Lerp(0.7f, 1.0f, static_cast<float>(rand->NextDouble()));
		float uvScaleY = MathHelper::Lerp(0.7f, 1.0f, static_cast<float>(rand->NextDouble()));
		float uvOffsetX = MathHelper::Lerp(0.0f, 1.0f - uvScaleX, static_cast<float>(rand->NextDouble()));
		float uvOffsetY = MathHelper::Lerp(0.0f, 1.0f - uvScaleY, static_cast<float>(rand->NextDouble()));

		bool flipU = rand->Next(2) == 0;
		bool flipV = rand->Next(2) == 0;

		float u0 = uvOffsetX;
		float u1 = uvOffsetX + uvScaleX;
		float v0 = uvOffsetY;
		float v1 = uvOffsetY + uvScaleY;

		if (flipU)
		{
//C# TO C++ CONVERTER TODO TASK: C++ has no equivalent to the C# deconstruction assignments:
			(u0, u1) = (u1, u0);
		}

		if (flipV)
		{
//C# TO C++ CONVERTER TODO TASK: C++ has no equivalent to the C# deconstruction assignments:
			(v0, v1) = (v1, v0);
		}

		constexpr float jitter = 0.18f;
		auto o0 = new Vector2(RandomRange(rand, -jitter, jitter), RandomRange(rand, -jitter, jitter));
		auto o1 = new Vector2(RandomRange(rand, -jitter, jitter), RandomRange(rand, -jitter, jitter));
		auto o2 = new Vector2(RandomRange(rand, -jitter, jitter), RandomRange(rand, -jitter, jitter));
		auto o3 = new Vector2(RandomRange(rand, -jitter, jitter), RandomRange(rand, -jitter, jitter));

		auto c0 = new Vector3(-1.0f * scaleX + o0->X, 0.0f, -1.0f * scaleZ + o0->Y);
		auto c1 = new Vector3(1.0f * scaleX + o1->X, 0.0f, -1.0f * scaleZ + o1->Y);
		auto c2 = new Vector3(-1.0f * scaleX + o2->X, 0.0f, 1.0f * scaleZ + o2->Y);
		auto c3 = new Vector3(1.0f * scaleX + o3->X, 0.0f, 1.0f * scaleZ + o3->Y);

		Vector2 tempVar(u0, v0);
		_quadVerts[0] = new VertexPositionTexture(c0, &tempVar);
		Vector2 tempVar2(u1, v0);
		_quadVerts[1] = new VertexPositionTexture(c1, &tempVar2);
		Vector2 tempVar3(u0, v1);
		_quadVerts[2] = new VertexPositionTexture(c2, &tempVar3);
		Vector2 tempVar4(u1, v1);
		_quadVerts[3] = new VertexPositionTexture(c3, &tempVar4);

		setBlendState(getBlendState()->NonPremultiplied);
		setLightEnabled(false);
		setIsTransparent(true);
		float scaleMul = MathHelper::Lerp(0.85f, 1.25f, static_cast<float>(rand->NextDouble()));
		setScale(1.0f * scaleMul);
		Vector3 tempVar5(0.0f, 0.0f, MathHelper::Lerp(0.0f, MathHelper::TwoPi, static_cast<float>(rand->NextDouble())));
		setAngle(&tempVar5);

//C# TO C++ CONVERTER TODO TASK: A 'delete c3' statement was not added since c3 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete c2' statement was not added since c2 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete c1' statement was not added since c1 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete c0' statement was not added since c0 was passed to a method or constructor. Handle memory management manually.
		delete o3;
		delete o2;
		delete o1;
		delete o0;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BloodStainEffect::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::Load();

		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		auto textureData = await TextureLoader::getInstance()->Prepare(getTexturePath());

		if (textureData != nullptr)
		{
			_texture = TextureLoader::getInstance()->GetTexture2D(getTexturePath());
		}
		else
		{
			setStatus(GameControlStatus::Error);
		}
	}

	void BloodStainEffect::Update(GameTime *gameTime)
	{
		EffectObject::Update(gameTime);

		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_life -= dt;
		if (_life <= 0.0f)
		{
			getWorld() == nullptr ? nullptr : getWorld()->RemoveObject(this);
			delete this;
			return;
		}

		setAlpha(MathHelper::Clamp(_life / LifeTotal, 0.0f, 2.0f));

		if (!getVisible())
		{
			return;
		}

		auto terrain = getWorld() == nullptr ? nullptr : getWorld()->getTerrain();
		if (terrain == nullptr)
		{
			return;
		}

		float groundZ = terrain->RequestTerrainHeight(getPosition()->X, getPosition()->Y) + GroundOffset;
		if (MathF::Abs(getPosition()->Z - groundZ) > 0.01f)
		{
			Vector3 tempVar(getPosition()->X, getPosition()->Y, groundZ);
			setPosition(&tempVar);
		}
	}

	void BloodStainEffect::Draw(GameTime *gameTime)
	{
		if (!getVisible() || _texture == nullptr)
		{
			return;
		}

		auto gd = GraphicsManager::getInstance()->getGraphicsDevice();
		auto effect = GraphicsManager::getInstance()->getAlphaTestEffect3D();

		auto previousBlendState = gd->BlendState;
		auto previousSampler = gd->SamplerStates[0];
		auto previousDepthState = gd->DepthStencilState;
		auto previousRasterizer = gd->RasterizerState;
		auto previousDiffuse = effect->DiffuseColor;
		auto previousAlpha = effect->Alpha;
		auto previousVertexColor = effect->VertexColorEnabled;
		auto previousTexture = effect->Texture;

		try
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
