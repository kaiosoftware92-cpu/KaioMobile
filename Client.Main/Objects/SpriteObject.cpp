#include "SpriteObject.h"
#include "../Models/GameControlStatus.h"
#include "../Constants.h"
#include "../Helpers/SpriteBatchScope.h"

using namespace Client::Data::Texture;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects
{

	SpriteBatch *SpriteObject::getSpriteBatch() const
	{
		return SpriteBatch;
	}

	void SpriteObject::setSpriteBatch(SpriteBatch *value)
	{
		SpriteBatch = value;
	}

	Texture2D *SpriteObject::getSpriteTexture() const
	{
		return SpriteTexture;
	}

	void SpriteObject::setSpriteTexture(Texture2D *value)
	{
		SpriteTexture = value;
	}

	TextureData *SpriteObject::getTextureData() const
	{
		return TextureData;
	}

	void SpriteObject::setTextureData(TextureData *value)
	{
		TextureData = value;
	}

	SpriteObject::SpriteObject()
	{
		setBoundingBoxColor(Color::Red);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *SpriteObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await WorldObject::Load();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setTextureData(await TextureLoader::getInstance()->Prepare(getTexturePath()));

		if (getTextureData() != nullptr)
		{
			setSpriteBatch(GraphicsManager::getInstance()->getSprite());
			setSpriteTexture(TextureLoader::getInstance()->GetTexture2D(getTexturePath()));
		}
		else
		{
			setStatus(Models::GameControlStatus::Error);
		}
	}

	void SpriteObject::Draw(GameTime *gameTime)
	{
		WorldObject::Draw(gameTime);

		if (!getVisible() || getSpriteTexture() == nullptr)
		{
			return;
		}

		// Project world position to screen
		Vector3 *projected = getGraphicsDevice()->Viewport.Project(getWorldPosition()->Translation, Camera::getInstance()->getProjection(), Camera::getInstance()->getView(), Matrix::Identity);

		// Projected coordinates are already in the correct space

		// Keep sprite scaling in Draw to avoid per-frame projection work in Update (many sprite effects).
		float worldScaleX = getWorldPosition()->Right->Length();
		float distanceToCamera = Vector3::Distance(Camera::getInstance()->getPosition(), getWorldPosition()->Translation);
		float scaleFactor = getScale() / (MathF::Max(distanceToCamera, 0.1f) / Constants::TERRAIN_SIZE);
		_scaleMix = scaleFactor * worldScaleX * Constants::RENDER_SCALE;

		float layerDepth = MathHelper::Clamp(projected->Z, 0.0f, 1.0f);

		// If SpriteBatch is not begun, open a local SpriteBatchScope
		if (!Helpers::SpriteBatchScope::getBatchIsBegun())
		{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new Helpers.SpriteBatchScope(GraphicsManager.Instance.Sprite, SpriteSortMode.Deferred, BlendState, SamplerState.PointClamp, DepthState))
			{
				Helpers::SpriteBatchScope tempVar = Helpers::SpriteBatchScope(GraphicsManager::getInstance()->getSprite(), SpriteSortMode::Deferred, getBlendState(), SamplerState::PointClamp, getDepthState());
				DrawSprite(projected, layerDepth);
			}
		}
		else
		{
			DrawSprite(projected, layerDepth);
		}
	}

	void SpriteObject::DrawSprite(Vector3 *projected, float layerDepth)
	{
		auto sb = GraphicsManager::getInstance()->getSprite();
		Color *color = getLightEnabled() ? new Color(getLight()) * getTotalAlpha() : Color::White * getTotalAlpha();

		Vector2 tempVar(projected->X, projected->Y);
		Vector2 tempVar2(getSpriteTexture()->Width / 2.0f, getSpriteTexture()->Height / 2.0f);
		sb->Draw(getSpriteTexture(), &tempVar, nullptr, color, getTotalAngle()->Z, &tempVar2, _scaleMix, SpriteEffects::None, layerDepth);
	}

	SpriteObject::~SpriteObject()
	{
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
		setSpriteBatch(nullptr);
		setSpriteTexture(nullptr);
	}
}
