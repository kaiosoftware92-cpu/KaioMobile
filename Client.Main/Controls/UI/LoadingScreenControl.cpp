#include "LoadingScreenControl.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game
{

	std::wstring LoadingScreenControl::getMessage() const
	{
		return _pendingMessage;
	}

	void LoadingScreenControl::setMessage(const std::wstring &value)
	{
		_pendingMessage = (value != nullptr) ? value : L"Loading...";
	}

	float LoadingScreenControl::getProgress() const
	{
		return _progress;
	}

	void LoadingScreenControl::setProgress(float value)
	{
		_progress = MathHelper::Clamp(value, 0.0f, 1.0f);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *LoadingScreenControl::Load()
	{
		_font = GraphicsManager::getInstance()->getFont();
		_basicEffect = new BasicEffect(getGraphicsDevice());
		_basicEffect->VertexColorEnabled = true;
		_basicEffect->Projection = Matrix::CreateOrthographicOffCenter(0, UiScaler::getVirtualSize()->X, UiScaler::getVirtualSize()->Y, 0, 0, 1);
		_basicEffect->View = Matrix::Identity;
		_basicEffect->World = Matrix::Identity;
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await GameControl::Load();
	}

	std::vector<VertexPositionColor*> LoadingScreenControl::CreateRectangleVertices(Vector2 *pos, Vector2 *size, Color *color)
	{
		Vector3 tempVar(pos->X, pos->Y, 0);
		Vector3 tempVar4(pos->X + size->X, pos->Y + size->Y, 0);
		Vector3 tempVar3(pos->X, pos->Y + size->Y, 0);
		Vector3 tempVar2(pos->X + size->X, pos->Y, 0);
		return [new VertexPositionColor(&tempVar, color)][new VertexPositionColor(&tempVar2, color)][new VertexPositionColor(&tempVar3, color)][new VertexPositionColor(&tempVar4, color)];
	}

	void LoadingScreenControl::DrawProgressBar()
	{
		if (_basicEffect == nullptr || getProgress() <= 0.0f)
		{
			return; // Don't draw if no progress or effect not ready
		}

		auto gd = GraphicsManager::getInstance()->getGraphicsDevice();
		int barWidth = UiScaler::getVirtualSize()->X - (ProgressBarMargin * 2);
		int barX = ProgressBarMargin;
		int barY = UiScaler::getVirtualSize()->Y - ProgressBarHeight - ProgressBarYOffset; // Positioned near bottom

		auto bgPos = new Vector2(barX, barY);
		auto bgSize = new Vector2(barWidth, ProgressBarHeight);
		auto progressFillSize = new Vector2(barWidth * getProgress(), ProgressBarHeight);

		auto bgVertices = CreateRectangleVertices(bgPos, bgSize, Color::DarkSlateGray * 0.8f);
		auto progressVertices = CreateRectangleVertices(bgPos, progressFillSize, Color::ForestGreen * 0.9f);

		_basicEffect->TextureEnabled = false;
		_basicEffect->VertexColorEnabled = true;

		for (auto pass : *_basicEffect->CurrentTechnique.Passes)
		{
			pass->Apply();
			gd->DrawUserPrimitives(PrimitiveType::TriangleStrip, bgVertices, 0, 2);
			if (getProgress() > 0)
			{
				gd->DrawUserPrimitives(PrimitiveType::TriangleStrip, progressVertices, 0, 2);
			}
		}

//C# TO C++ CONVERTER TODO TASK: A 'delete progressFillSize' statement was not added since progressFillSize was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete bgSize' statement was not added since bgSize was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete bgPos' statement was not added since bgPos was passed to a method or constructor. Handle memory management manually.
	}

	void LoadingScreenControl::Draw(GameTime *gameTime)
	{
		if (!getVisible())
		{
			return;
		}

		auto gd = GraphicsManager::getInstance()->getGraphicsDevice();
		auto spriteBatch = GraphicsManager::getInstance()->getSprite();

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(spriteBatch, SpriteSortMode.Deferred, BlendState.AlphaBlend, SamplerState.PointClamp, DepthStencilState.None, RasterizerState.CullNone, transform: UiScaler.SpriteTransform))
		{
			SpriteBatchScope tempVar = SpriteBatchScope(spriteBatch, SpriteSortMode::Deferred, BlendState::AlphaBlend, SamplerState::PointClamp, DepthStencilState::None, RasterizerState::CullNone, nullptr, std::make_optional(UiScaler::getSpriteTransform()));
			// Background Dim
			Rectangle tempVar2(0, 0, UiScaler::getVirtualSize()->X, UiScaler::getVirtualSize()->Y);
			spriteBatch->Draw(GraphicsManager::getInstance()->getPixel(), &tempVar2, Color::Black * 0.75f); // Semi-transparent black background

			// Loading Message
			if (_font != nullptr)
			{
				auto text = getMessage();
				Vector2 *size = _font->MeasureString(text);
				Vector2 *pos = new Vector2((UiScaler::getVirtualSize()->X - size->X) * 0.5f, (UiScaler::getVirtualSize()->Y - size->Y) * 0.5f - ProgressBarHeight); // Position text above progress bar

				spriteBatch->DrawString(_font, text, pos + Vector2::One, Color::Black * 0.7f); // Shadow
				spriteBatch->DrawString(_font, text, pos, Color::White);

//C# TO C++ CONVERTER TODO TASK: A 'delete pos' statement was not added since pos was passed to a method or constructor. Handle memory management manually.
			}
		}

		// Draw Progress Bar using BasicEffect (outside of SpriteBatchScope for Sprite)
		DrawProgressBar();

		// We call base.Draw(gameTime) if LoadingScreenControl itself might have child controls
		// For now, it's simple, so it might not be strictly necessary.
		// base.Draw(gameTime); 
	}
}
