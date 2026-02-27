#include "BubbleParticleSystem.h"
#include "../../MuGame.h"
#include "../../Constants.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BubbleParticleSystem::Load()
	{
		// Load bubble texture (ensure that Bubbles.png has proper transparency settings)
		_bubbleTexture = MuGame::getInstance()->Content->Load<Texture2D*>(L"Bubbles");

		// Generate initial bubbles
		for (int i = 0; i < MAX_BUBBLES; i++)
		{
			_bubbles[i] = CreateBubble(true);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::Load();
	}

	void BubbleParticleSystem::Update(GameTime *gameTime)
	{
		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		// Update each bubble
		for (int i = 0; i < _bubbles.size(); i++)
		{
			auto b = _bubbles[i];
			b.Life += dt;

			SyncBubbleTransform(b);

			// If bubble's lifetime is over, reset it
			if (b.Life >= b.MaxLife)
			{
				_bubbles[i] = CreateBubble();
			}
			else
			{
				_bubbles[i] = b;
			}
		}

		EffectObject::Update(gameTime);
	}

	void BubbleParticleSystem::Draw(GameTime *gameTime)
	{
		if (_bubbleTexture == nullptr)
		{
			return;
		}

		// Don't render bubbles in normal Draw pass
		DrawBoundingBox2D();
		EffectObject::Draw(gameTime);
	}

	void BubbleParticleSystem::DrawAfter(GameTime *gameTime)
	{
		if (_bubbleTexture == nullptr)
		{
			return;
		}

		auto sb = GraphicsManager::getInstance()->getSprite();

		// Render bubbles with depth write enabled so they can occlude other objects
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(sb, SpriteSortMode.Immediate, BlendState.AlphaBlend, SamplerState.LinearClamp, DepthStencilState.Default, RasterizerState.CullNone))
		{
			SpriteBatchScope tempVar = SpriteBatchScope(sb, SpriteSortMode::Immediate, getBlendState()->AlphaBlend, SamplerState::LinearClamp, DepthStencilState::Default, RasterizerState::CullNone);
			for (int i = 0; i < _bubbles.size(); i++)
			{
				DrawBubbleBillboard(_bubbles[i]);
			}
		}

		EffectObject::DrawAfter(gameTime);
	}

	void BubbleParticleSystem::DrawBoundingBox2D()
	{
		// Use the public Font instead of the private `_font`
		auto font = GraphicsManager::getInstance()->getFont();
		if (!(Constants::DRAW_BOUNDING_BOXES && getIsMouseHover() && font != nullptr))
		{
			return;
		}

		// Build the diagnostic text
		auto sbInfo = new StringBuilder();
		sbInfo->appendLine(GetType()->Name);
		sbInfo->append(L"Type ID: ")->appendLine(std::to_wstring(getType()));
		sbInfo->append(L"Alpha: ")->appendLine(std::to_wstring(getTotalAlpha()));
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
		sbInfo->append(L"X: ")->append(getPosition()->X)->append(L" Y: ")->append(getPosition()->Y)->append(L" Z: ")->appendLine(getPosition()->Z.ToString());
		sbInfo->append(L"Depth: ")->appendLine(std::to_wstring(getDepth()));
		sbInfo->append(L"Render order: ")->appendLine(std::to_wstring(getRenderOrder()));
		sbInfo->append(L"DepthStencilState: ")->append(getDepthState()->Name);
		std::wstring objectInfo = sbInfo->toString();

		float scaleFactor = getDebugFontSize() / Constants::BASE_FONT_SIZE;
		Vector2 *textSize = font->MeasureString(objectInfo) * scaleFactor;

		// Project into screen space
		Vector3 *worldTextPos = new Vector3((getBoundingBoxWorld()->Min.X + getBoundingBoxWorld()->Max.X) / 2, getBoundingBoxWorld()->Max.Y + 0.5f, (getBoundingBoxWorld()->Min.Z + getBoundingBoxWorld()->Max.Z) / 2);
		Vector3 *proj = getGraphicsDevice()->Viewport.Project(worldTextPos, Camera::getInstance()->getProjection(), Camera::getInstance()->getView(), Matrix::Identity);

		// Projected coordinates are already in the correct space

		Vector2 *baseTextPos = new Vector2(proj->X - textSize->X / 2, proj->Y);

		// Save prior GPU states
		auto prevBlend = getGraphicsDevice()->BlendState;
		auto prevDepth = getGraphicsDevice()->DepthStencilState;
		auto prevRaster = getGraphicsDevice()->RasterizerState;

		auto sb = GraphicsManager::getInstance()->getSprite();
		auto pixel = GraphicsManager::getInstance()->getPixel(); // public 1×1 white texture

		// Draw background+border+text inside a SpriteBatchScope
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(sb, SpriteSortMode.Deferred, BlendState.AlphaBlend, SamplerState.PointClamp, DepthStencilState.None, RasterizerState.CullNone))
		{
			SpriteBatchScope tempVar = SpriteBatchScope(sb, SpriteSortMode::Deferred, getBlendState()->AlphaBlend, SamplerState::PointClamp, DepthStencilState::None, RasterizerState::CullNone);
			// background
			auto bgRect = new Rectangle(static_cast<int>(baseTextPos->X) - 5, static_cast<int>(baseTextPos->Y) - 5, static_cast<int>(textSize->X) + 10, static_cast<int>(textSize->Y) + 10);
			Color tempVar2(0, 0, 0, 180);
			sb->Draw(pixel, bgRect, &tempVar2);

			// border
			auto borderRect = new Rectangle(bgRect->X - 1, bgRect->Y - 1, bgRect->Width + 2, bgRect->Height + 2);
			sb->Draw(pixel, borderRect, Color::White * 0.3f);

			// text
			sb->DrawString(font, objectInfo, baseTextPos, Color::Yellow, 0.0f, Vector2::Zero, scaleFactor, SpriteEffects::None, 0.0f);

//C# TO C++ CONVERTER TODO TASK: A 'delete borderRect' statement was not added since borderRect was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete bgRect' statement was not added since bgRect was passed to a method or constructor. Handle memory management manually.
		}

		// restore GPU states
		getGraphicsDevice()->BlendState = prevBlend;
		getGraphicsDevice()->DepthStencilState = prevDepth;
		getGraphicsDevice()->RasterizerState = prevRaster;

//C# TO C++ CONVERTER TODO TASK: A 'delete baseTextPos' statement was not added since baseTextPos was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete worldTextPos' statement was not added since worldTextPos was passed to a method or constructor. Handle memory management manually.
		delete sbInfo;
	}

	void BubbleParticleSystem::DrawBubbleBillboard(Bubble bubble)
	{
		// Project the bubble's 3D position to 2D screen coordinates
		Vector3 *screenPos = getGraphicsDevice()->Viewport.Project(bubble.Position, Camera::getInstance()->getProjection(), Camera::getInstance()->getView(), Matrix::Identity);

		// Skip if behind camera
		if (screenPos->Z < 0.0f || screenPos->Z > 1.0f)
		{
			return;
		}

		// Apply render scale to bubble size only (keep original positioning)
		float scale = (bubble.Size / _bubbleTexture->Width) * Constants::RENDER_SCALE;
		auto spriteBatch = GraphicsManager::getInstance()->getSprite();

		// Use actual depth from projection for proper depth testing
		Vector2 tempVar(screenPos->X, screenPos->Y);
		Vector2 tempVar2(_bubbleTexture->Width / 2.0f, _bubbleTexture->Height / 2.0f);
		spriteBatch->Draw(_bubbleTexture, &tempVar, nullptr, Color::White, 0.0f, &tempVar2, scale, SpriteEffects::None, screenPos->Z);
	}

	void BubbleParticleSystem::SyncBubbleTransform(Bubble &bubble)
	{
		// Keep a stabilized Y axis while animating X/Z offsets
		bubble.Position->Y = bubble.BasePosition->Y;
		bubble.Position->Z = bubble.BasePosition->Z + bubble.Speed * bubble.Life;
		bubble.Position->X = bubble.BasePosition->X + bubble.SwayAmplitude * static_cast<float>(std::sin(bubble.Life * bubble.SwayFrequency + bubble.SwayPhase));
	}

	BubbleParticleSystem::Bubble BubbleParticleSystem::CreateBubble(bool randomizeLife)
	{
		Bubble b = Bubble();
		float range = 100.0f; // Area in which bubbles can spawn
		float x = static_cast<float>(_rnd->NextDouble() * range - range / 2) + getPosition()->X;
		float y = static_cast<float>(_rnd->NextDouble() * range - range / 2) + getPosition()->Y;
		float z = getPosition()->Z; // Start at base Z level

		// Set base position and initial position
		b.BasePosition = new Vector3(x, y, z);
		b.Position = b.BasePosition;

		b.Speed = MathHelper::Lerp(MIN_SPEED, MAX_SPEED, static_cast<float>(_rnd->NextDouble()));
		b.Size = MathHelper::Lerp(MIN_SIZE, MAX_SIZE, static_cast<float>(_rnd->NextDouble()));
		b.MaxLife = MathHelper::Lerp(MIN_LIFE, MAX_LIFE, static_cast<float>(_rnd->NextDouble()));
		b.Life = randomizeLife ? static_cast<float>(_rnd->NextDouble()) * b.MaxLife : 0.0f;

		// Set random oscillation parameters
		b.SwayAmplitude = MathHelper::Lerp(5.0f, 20.0f, static_cast<float>(_rnd->NextDouble()));
		b.SwayFrequency = MathHelper::Lerp(1.0f, 2.0f, static_cast<float>(_rnd->NextDouble()));
		b.SwayPhase = static_cast<float>(_rnd->NextDouble()) * MathHelper::TwoPi;

		SyncBubbleTransform(b);

		return b;
	}
}
