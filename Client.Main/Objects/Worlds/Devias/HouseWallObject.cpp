#include "HouseWallObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Devias
{

Random *const HouseWallObject::_rand = new Random();

	bool HouseWallObject::getIsTransparent() const
	{
		return _isTransparent || (getAlpha() < 0.99f);
	}

	bool HouseWallObject::getIsStaticForCaching() const
	{
		return false;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *HouseWallObject::Load()
	{
		setBlendState(getBlendState()->AlphaBlend);
		setLightEnabled(true);

		if (getType() == 78)
		{
			// Enable flicker effect for mesh 3
			_flickerEnabled = true;
			_flickerStart = 1.0f;
			_flickerTarget = 0.85f + static_cast<float>(_rand->NextDouble()) * 0.15f; // Range 0.85–1.0
			_flickerDur = 0.1f + static_cast<float>(_rand->NextDouble()) * 0.1f; // Range 0.10–0.20 seconds
			_flickerElapsed = 0.0f;

			setBlendMesh(3);
			setBlendMeshState(getBlendState()->Additive);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object3/Object{0}.bmd", getType() + 1)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void HouseWallObject::Update(GameTime *gameTime)
	{
		_isTransparent = false;
		ModelObject::Update(gameTime);

		not_Keyword *WalkableWorldControl = dynamic_cast<not_Keyword*>(getWorld());
		if (WalkableWorldControl != nullptr walkableWorld)
		{
			return;
		}

		if (_flickerEnabled)
		{
			float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
			_flickerElapsed += dt;

			if (_flickerElapsed >= _flickerDur)
			{
				_flickerStart = _flickerTarget;
				_flickerTarget = 0.85f + static_cast<float>(_rand->NextDouble()) * 0.15f;
				_flickerDur = 0.1f + static_cast<float>(_rand->NextDouble()) * 0.1f;
				_flickerElapsed = 0.0f;
			}

			float t = MathHelper::Clamp(_flickerElapsed / _flickerDur, 0.0f, 1.0f);
			float smoothStep = t * t * (3.0f - 2.0f * t); // Smooth interpolation
			_flickerAlpha = MathHelper::Lerp(_flickerStart, _flickerTarget, smoothStep);
		}

		Vector2 *playerPos = walkableWorld::Walker::Location * ScaleLocation;

		if (getType() == 75 || getType() == 76 || getType() == 77 || getType() == 78)
		{
			// Check if player is behind the wall
			bool isBehind = (playerPos->X < getPosition()->X) && (std::abs(playerPos->X - getPosition()->X) < 300.0f);
			bool isWithinY = std::abs(playerPos->Y - getPosition()->Y) <= Y_PROXIMITY_THRESHOLD;
			float targetAlpha = (isBehind && isWithinY) ? TARGET_ALPHA : 1.0f;

			if (isBehind && isWithinY)
			{
				_isTransparent = true;
			}

			_alpha = MathHelper::Lerp(_alpha, targetAlpha, FADE_SPEED);
			setAlpha(_alpha);
		}
		else if (getType() == static_cast<unsigned short>(ModelType::Fence01) || getType() == static_cast<unsigned short>(ModelType::Fence02) || getType() == static_cast<unsigned short>(ModelType::Carriage01) || getType() == static_cast<unsigned short>(ModelType::Carriage02))
		{
			// Fade fence objects when player is under the roof
			bool playerInside = walkableWorld->HeroTile == 3 || walkableWorld::HeroTile >= 10;
			float targetAlpha = playerInside ? 0.0f : 1.0f;
			setAlpha(MathHelper::Lerp(getAlpha(), targetAlpha, FADE_SPEED));
		}

		IsTransparent = (getAlpha() < 0.99f) || _isTransparent;
	}

	void HouseWallObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}

	void HouseWallObject::DrawMesh(int mesh)
	{
		if (_flickerEnabled && mesh == getBlendMesh())
		{
			float originalAlpha = getAlpha();
			auto device = getGraphicsDevice();
			auto originalBlendState = device->BlendState;

			if (_isTransparent)
			{
				device->BlendState = getBlendState()->AlphaBlend;
				// Apply minimum alpha with flicker when transparent
				setAlpha(std::max(TARGET_ALPHA, originalAlpha) * _flickerAlpha);
			}
			else
			{
				// Normal flicker when opaque
				setAlpha(originalAlpha * _flickerAlpha);
			}

			ModelObject::DrawMesh(mesh);

			setAlpha(originalAlpha);
			device->BlendState = originalBlendState;
		}
		else
		{
			ModelObject::DrawMesh(mesh);
		}
	}
}
