#include "ShipWaterPathObject.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Data::BMD;

namespace Client::Main::Objects::Worlds::Login
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ShipWaterPathObject::Load()
	{
		// Configure properties for ship water effect
		setBlendState(getBlendState()->NonPremultiplied);
		setLightEnabled(true);
		setIsTransparent(true);
		setBlendMeshState(getBlendState()->Additive);
		setAlpha(1.0f);

		// Load the model for ship water path
		auto idx = std::to_wstring(getType() + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object95/Object{0}.bmd", idx)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		Vector3 tempVar(getPosition()->X,getPosition()->Y,getPosition()->Z + 15.0f);
		setPosition(&tempVar);

		// Store original texture coordinates for each mesh
		if (getModel() == nullptr ? nullptr :!getModel()->getMeshes().empty() && getModel()->getMeshes().size() > 0)
		{
			_originalTexCoords = std::vector<std::vector<BMDTexCoord>>(getModel()->getMeshes().size());

			for (int meshIndex = 0; meshIndex < getModel()->getMeshes().size(); meshIndex++)
			{
				auto mesh = getModel()->getMeshes()[meshIndex];
				if (!mesh->getTexCoords().empty() && mesh->getTexCoords().size() > 0)
				{
					_originalTexCoords[meshIndex] = std::vector<BMDTexCoord>(mesh->getTexCoords().size());
					std::copy_n(mesh->TexCoords.begin(), mesh->getTexCoords().size(), _originalTexCoords[meshIndex].begin());
				}
			}
		}
	}

	void ShipWaterPathObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		if (getModel() == nullptr ? nullptr : getModel()->getMeshes().empty() || getModel()->getMeshes().empty() || _originalTexCoords.empty())
		{
			return;
		}

		_accumulatedTime += gameTime->ElapsedGameTime.TotalSeconds;

		float totalOffset = static_cast<float>(_accumulatedTime * TEXTURE_SCROLL_SPEED);

		for (int meshIndex = 0; meshIndex < getModel()->getMeshes().size(); meshIndex++)
		{
			auto mesh = getModel()->getMeshes()[meshIndex];
			if (mesh->getTexCoords().empty() || _originalTexCoords[meshIndex].empty())
			{
				continue;
			}

			int texCoordCount = std::min(mesh->getTexCoords().size(), _originalTexCoords[meshIndex].size());

			for (int i = 0; i < texCoordCount; i++)
			{
				auto originalCoord = _originalTexCoords[meshIndex][i];
				auto newCoord = originalCoord;

				newCoord.V = originalCoord.V - totalOffset;

				mesh->getTexCoords()[i] = newCoord;
			}
		}

		InvalidateBuffers();
	}

	void ShipWaterPathObject::Draw(GameTime *gameTime)
	{
		auto prevSamplerState = getGraphicsDevice()->SamplerStates[0];
		getGraphicsDevice()->SamplerStates[0] = SamplerState::LinearWrap;

		ModelObject::Draw(gameTime);

		getGraphicsDevice()->SamplerStates[0] = prevSamplerState;
	}
}
