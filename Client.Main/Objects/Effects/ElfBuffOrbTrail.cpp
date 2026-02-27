//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ElfBuffOrbTrail.h"
#include "../../MuGame.h"
#include "../../Helpers/SpriteBatchScope.h"

using namespace Client::Data::Texture;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::function<Vector3*()> ElfBuffOrbTrail::getSamplePoint() const
	{
		return SamplePoint;
	}

	void ElfBuffOrbTrail::setSamplePoint(const std::function<Vector3*()> &value)
	{
		SamplePoint = value;
	}

	std::function<Vector3*()> ElfBuffOrbTrail::getReferencePoint() const
	{
		return ReferencePoint;
	}

	void ElfBuffOrbTrail::setReferencePoint(const std::function<Vector3*()> &value)
	{
		ReferencePoint = value;
	}

	ElfBuffOrbTrail::ElfBuffOrbTrail(Color *color, float scale) : _baseColor(color), _baseScale(scale), _baseLifetime(MathHelper::Lerp(1.2f, 1.8f, static_cast<float>(MuGame::getRandom()->NextDouble()))), _lifetimeJitter(MathHelper::Lerp(0.18f, 0.32f, static_cast<float>(MuGame::getRandom()->NextDouble())))
	{

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);
		BoundingBox tempVar(Vector3::Zero, Vector3::Zero);
		setBoundingBoxLocal(&tempVar);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ElfBuffOrbTrail::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::Load();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		auto textureData = await TextureLoader::getInstance()->Prepare(L"Effect/Shiny05.jpg");
		if (textureData != nullptr)
		{
			_texture = TextureLoader::getInstance()->GetTexture2D(L"Effect/Shiny05.jpg");
		}
	}

	void ElfBuffOrbTrail::Update(GameTime *gameTime)
	{
		EffectObject::Update(gameTime);

		if (getStatus() != GameControlStatus::Ready || getHidden())
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		if (dt <= 0.0f)
		{
			return;
		}

		// Age existing points and remove expired ones
		for (int i = 0; i < MaxPoints; i++)
		{
			if (!_points[i].Active)
			{
				continue;
			}

			_points[i].Age += dt;
			if (_points[i].Age >= _points[i].Lifetime)
			{
				_points[i].Active = false;
				_pointCount--;
			}
		}

		// Sample new position
		if (getSamplePoint() == nullptr || getReferencePoint() == nullptr)
		{
			return;
		}

		Vector3 *currentOrb = getSamplePoint()->Invoke();
		Vector3 *currentRef = getReferencePoint()->Invoke();
		Vector3 *currentOffset = currentOrb - currentRef;

		if (!_hasLastPosition)
		{
			AddPoint(currentOffset);
			_lastOffset = currentOffset;
			_hasLastPosition = true;
			return;
		}

		_timeSinceLastSample += dt;
		float distSq = Vector3::DistanceSquared(currentOffset, _lastOffset);

		if (distSq >= MinDistanceSq || _timeSinceLastSample >= MaxSampleInterval)
		{
			AddPoint(currentOffset);
			_lastOffset = currentOffset;
			_timeSinceLastSample = 0.0f;
		}
	}

	void ElfBuffOrbTrail::AddPoint(Vector3 *offset)
	{
		// Find next available slot
		int slot = -1;
		for (int i = 0; i < MaxPoints; i++)
		{
			int idx = (_headIndex + i) % MaxPoints;
			if (!_points[idx].Active)
			{
				slot = idx;
				break;
			}
		}

		// If no slot available, overwrite oldest
		if (slot == -1)
		{
			float maxAge = -1.0f;
			for (int i = 0; i < MaxPoints; i++)
			{
				if (_points[i].Age / MathF::Max(_points[i].Lifetime, float::Epsilon) > maxAge)
				{
					maxAge = _points[i].Age / MathF::Max(_points[i].Lifetime, float::Epsilon);
					slot = i;
				}
			}
			_pointCount--;
		}

		// Add slight random jitter for organic feel
		Vector3 *jitter = new Vector3(MathHelper::Lerp(-1.5f, 1.5f, static_cast<float>(MuGame::getRandom()->NextDouble())), MathHelper::Lerp(-1.5f, 1.5f, static_cast<float>(MuGame::getRandom()->NextDouble())), MathHelper::Lerp(-1.5f, 1.5f, static_cast<float>(MuGame::getRandom()->NextDouble())));

		float lifetime = _baseLifetime * MathHelper::Lerp(1.0f - _lifetimeJitter, 1.0f + _lifetimeJitter, static_cast<float>(MuGame::getRandom()->NextDouble()));

		TrailPoint tempVar = TrailPoint();
		tempVar.Offset = offset + jitter;
		tempVar.Age = 0.0f;
		tempVar.Scale = _baseScale * MathHelper::Lerp(0.9f, 1.1f, static_cast<float>(MuGame::getRandom()->NextDouble()));
		tempVar.Lifetime = lifetime;
		tempVar.Active = true;
		_points[slot] = tempVar;
		_pointCount++;
		_headIndex = (slot + 1) % MaxPoints;

		delete jitter;
	}

	void ElfBuffOrbTrail::Draw(GameTime *gameTime)
	{
		EffectObject::Draw(gameTime);

		if (_texture == nullptr || _pointCount == 0 || getHidden() || getReferencePoint() == nullptr)
		{
			return;
		}

		auto sb = GraphicsManager::getInstance()->getSprite();
		auto camera = Camera::getInstance();
		auto viewport = getGraphicsDevice()->Viewport;

		// Get current reference position to convert offsets to world positions
		Vector3 *currentRef = getReferencePoint()->Invoke();

		// Distance scaling is effectively constant across the trail (points are close to each other).
		float refDistance = Vector3::Distance(camera->getPosition(), currentRef);
		float distScale = 1.0f / MathF::Max(refDistance / 800.0f, 0.1f);

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		void DrawPoints()
	//			{
	//				for (int i = 0; i < MaxPoints; i++)
	//				{
	//					if (!_points[i].Active)
	//						continue;
	//
	//					ref var point = ref _points[i];
	//
	//					float life = 1f - (point.Age / point.Lifetime);
	//					if (life <= 0f)
	//						continue;
	//
	//					// Convert offset to world position using current reference
	//					Vector3 worldPos = currentRef + point.Offset;
	//
	//					// Project to screen
	//					Vector3 projected = viewport.Project(worldPos, camera.Projection, camera.View, Matrix.Identity);
	//
	//					if (projected.Z < 0f || projected.Z > 1f)
	//						continue;
	//
	//					// Smooth fade: starts small, grows, then shrinks and fades
	//					float sizeCurve;
	//					if (life > 0.7f)
	//					{
	//						// Grow in
	//						float t = (life - 0.7f) / 0.3f;
	//						sizeCurve = MathHelper.Lerp(1f, 0.6f, t);
	//					}
	//					else
	//					{
	//						// Shrink out
	//						sizeCurve = life / 0.7f;
	//					}
	//
	//					float scale = point.Scale * distScale * sizeCurve * 0.5f * Constants.RENDER_SCALE;
	//
	//					// Alpha fades smoothly
	//					float alpha = life * life * TotalAlpha * 0.85f;
	//
	//					Color color = _baseColor * alpha;
	//
	//					sb.Draw(_texture, new Vector2(projected.X, projected.Y), nullptr, color, point.Age * 2f, new Vector2(_texture.Width / 2f, _texture.Height / 2f), scale, SpriteEffects.None, projected.Z);
	//				}
	//			}

		if (!Helpers::SpriteBatchScope::getBatchIsBegun())
		{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new Helpers.SpriteBatchScope(sb, SpriteSortMode.Deferred, BlendState.Additive, SamplerState.LinearClamp, DepthStencilState.DepthRead))
			{
				Helpers::SpriteBatchScope tempVar = Helpers::SpriteBatchScope(sb, SpriteSortMode::Deferred, getBlendState()->Additive, SamplerState::LinearClamp, DepthStencilState::DepthRead);
				DrawPoints();
			}
		}
		else
		{
			DrawPoints();
		}
	}

	void ElfBuffOrbTrail::Clear()
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
