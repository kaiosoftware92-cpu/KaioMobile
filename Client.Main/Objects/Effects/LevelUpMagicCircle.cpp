#include "LevelUpMagicCircle.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring LevelUpMagicCircle::getTexturePath() const
	{
		return L"Effect/Magic_Ground2.jpg";
	}

	LevelUpMagicCircle::LevelUpMagicCircle(Vector3 *startPos)
	{
		setPosition(startPos);
		setIsTransparent(true);
		setBlendState(getBlendState()->NonPremultiplied);
		setScale(0.1f);
		setLightEnabled(false);
	}

	void LevelUpMagicCircle::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_life -= dt;
		if (_life <= 0.0f)
		{
			getWorld() == nullptr ? nullptr : getWorld()->RemoveObject(this);
			delete this;
			return;
		}

		float t = 1.0f - (_life / _lifeTotal);
		setScale(MathHelper::Lerp(0.1f, 5.0f, t));

		constexpr float fadeStartTime = 0.7f;
		if (t < fadeStartTime)
		{
			setAlpha(1.0f);
		}
		else
		{
			float fadeProgress = (t - fadeStartTime) / (1.0f - fadeStartTime);
			setAlpha(MathHelper::Lerp(1.0f, 0.0f, fadeProgress));
		}

		Vector3 tempVar(0, 0, static_cast<float>(gameTime->TotalGameTime.TotalSeconds * 0.5f));
		setAngle(&tempVar);
	}

	void LevelUpMagicCircle::Draw(GameTime *gameTime)
	{
		if (!getVisible() || getSpriteTexture() == nullptr)
		{
			return;
		}

		auto gd = GraphicsManager::getInstance()->getGraphicsDevice();
		auto effect = GraphicsManager::getInstance()->getAlphaTestEffect3D();

		Vector3 *originalDiffuse = effect->DiffuseColor;
		float originalAlpha = effect->Alpha;
		bool originalVertexColorEnabled = effect->VertexColorEnabled;

		try
		{
			Color *tint = new Color(255, 255, 100);

			effect->World = Matrix::CreateScale(getScale() * 75) * Matrix::CreateRotationX(-MathHelper::PiOver2) * Matrix::CreateRotationZ(getAngle()->Z) * Matrix::CreateTranslation(getPosition());
			effect->View = Camera::getInstance()->getView();
			effect->Projection = Camera::getInstance()->getProjection();
			effect->Texture = getSpriteTexture();
			effect->VertexColorEnabled = false;
			effect->DiffuseColor = tint->ToVector3();
			effect->Alpha = this->getAlpha();

			auto verts = std::vector<VertexPositionTexture*>(4);
			Vector3 tempVar(-1, 0, -1);
			Vector2 tempVar2(0, 0);
			verts[0] = new VertexPositionTexture(&tempVar, &tempVar2);
			Vector3 tempVar3(1, 0, -1);
			Vector2 tempVar4(1, 0);
			verts[1] = new VertexPositionTexture(&tempVar3, &tempVar4);
			Vector3 tempVar5(-1, 0, 1);
			Vector2 tempVar6(0, 1);
			verts[2] = new VertexPositionTexture(&tempVar5, &tempVar6);
			Vector3 tempVar7(1, 0, 1);
			Vector2 tempVar8(1, 1);
			verts[3] = new VertexPositionTexture(&tempVar7, &tempVar8);

			std::vector<short> idx = {0, 1, 2, 2, 1, 3};

			for (auto pass : *effect->CurrentTechnique.Passes)
			{
				pass->Apply();
				gd->DrawUserIndexedPrimitives(PrimitiveType::TriangleList, verts, 0, 4, idx, 0, 2);
			}

			delete tint;
		}
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the exception 'finally' clause:
		finally
		{
			effect->DiffuseColor = originalDiffuse;
			effect->Alpha = originalAlpha;
			effect->VertexColorEnabled = originalVertexColorEnabled;
		}
	}
}
