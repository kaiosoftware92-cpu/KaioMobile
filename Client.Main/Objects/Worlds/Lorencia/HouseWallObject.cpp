#include "HouseWallObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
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

		std::wstring idx = std::to_wstring(getType() - static_cast<unsigned short>(ModelType::HouseWall01) + 1)->PadLeft(2, L'0');

		if (idx == L"02")
		{
			// Enable flicker for mesh 4
			_flickerEnabled = true;
			_flickerStart = 1.0f;
			_flickerTarget = 0.85f + static_cast<float>(_rand->NextDouble()) * 0.15f; // 0.85–1.0
			_flickerDur = 0.1f + static_cast<float>(_rand->NextDouble()) * 0.1f; // 0.10–0.20s
			_flickerElapsed = 0.0f;

			setBlendMesh(4);
			setBlendMeshState(getBlendState()->Additive);
			setLightEnabled(true);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object1/HouseWall{0}.bmd", idx)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void HouseWallObject::Update(GameTime *gameTime)
	{
		_isTransparent = false;
		ModelObject::Update(gameTime);

		not_Keyword *WalkableWorldControl = dynamic_cast<not_Keyword*>(getWorld());
		if (WalkableWorldControl != nullptr world)
		{
			return;
		}

		// Set IsTransparent only when actual transparency is active
		IsTransparent = (getAlpha() < 0.99f) || _isTransparent;

		// Flicker effect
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
			float smoothStep = t * t * (3.0f - 2.0f * t);
			_flickerAlpha = MathHelper::Lerp(_flickerStart, _flickerTarget, smoothStep);
		}

		// Fade when player is behind the wall
		if (getType() >= 121 && getType() <= 124)
		{
			Vector2 *pPos = world::Walker::Location;

			bool behind = pPos->X * 100 < getPosition()->X && std::abs(pPos->X * 100 - getPosition()->X) < 300.0f;
			bool withinY = std::abs(pPos->Y * 100 - getPosition()->Y) <= Y_PROXIMITY_THRESHOLD + 50.0f;

			if (behind && withinY)
			{
				_isTransparent = true;
			}

			float target = (behind && withinY) ? TARGET_ALPHA : 1.0f;
			_alpha = MathHelper::Lerp(_alpha, target, FADE_SPEED);
			setAlpha(_alpha);
		}

		// Hide roof when player is inside
		if (getType() == static_cast<unsigned short>(ModelType::HouseWall05) || getType() == static_cast<unsigned short>(ModelType::HouseWall06))
		{
			_playerInside = world->HeroTile == 4;
			float target = _playerInside ? 0.0f : 1.0f;
			setAlpha(MathHelper::Lerp(getAlpha(), target, FADE_SPEED));
		}
	}

	void HouseWallObject::DrawMesh(int mesh)
	{
		if (_flickerEnabled && mesh == getBlendMesh())
		{
			float originalAlpha = getAlpha();
			auto device = getGraphicsDevice();
			auto originalBlend = device->BlendState;

			if (_isTransparent)
			{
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
			device->BlendState = originalBlend;
		}
		else
		{
			ModelObject::DrawMesh(mesh);
		}
	}
}
