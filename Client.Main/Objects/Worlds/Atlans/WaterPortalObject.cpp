#include "WaterPortalObject.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Data::BMD;

namespace Client::Main::Objects::Worlds::Atlans
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *WaterPortalObject::Load()
	{
		setBlendState(getBlendState()->NonPremultiplied);
		setLightEnabled(true);
		setIsTransparent(true);
		setBlendMeshState(getBlendState()->Additive);
		setAlpha(0.5f);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Object8/Object24.bmd")));

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		if (getModel() == nullptr ? nullptr :!getModel()->getMeshes().empty() && getModel()->getMeshes().size() > 0)
		{
			auto mesh = getModel()->getMeshes()[0];
			_originalTexCoords = std::vector<BMDTexCoord>(mesh->getTexCoords().size());
			std::copy_n(mesh->TexCoords.begin(), mesh->getTexCoords().size(), _originalTexCoords.begin());

			_originalVertices = std::vector<BMDTextureVertex>(mesh->getVertices().size());
			std::copy_n(mesh->Vertices.begin(), mesh->getVertices().size(), _originalVertices.begin());

			_vertexOffsets = std::vector<System::Numerics::Vector3>(mesh->getVertices().size());
		}

		// Set a slight blue tint for the texture
		Color tempVar(200, 220, 255);
		this->setColor(&tempVar);
	}

	float WaterPortalObject::CalculateWaveOffset(float x, float z, float time)
	{
		float wave1 = static_cast<float>(std::sin(time * WAVE_FREQUENCY + (x + z) * SPATIAL_FREQUENCY));
		float wave2 = static_cast<float>(std::sin(time * WAVE_FREQUENCY * 0.5f + (x - z) * SPATIAL_FREQUENCY * 1.3f)) * 0.5f;
		float wave3 = static_cast<float>(std::cos(time * WAVE_FREQUENCY * 0.7f + z * SPATIAL_FREQUENCY * 0.8f)) * 0.3f;
		return (wave1 + wave2 + wave3) * 0.33f;
	}

	void WaterPortalObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		if (getModel() == nullptr ? nullptr : getModel()->getMeshes().empty() || getModel()->getMeshes().empty() || _originalTexCoords.empty())
		{
			return;
		}

		// Update wave time uniformly
		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_waveTime += dt * 0.5f;

		// Update texture scrolling offset uniformly based on delta time
		_currentOffset = (_currentOffset + TEXTURE_SCROLL_SPEED * dt) % 1.0f;

		auto mesh = getModel()->getMeshes()[0];

		// Update vertex offsets based on wave effect
		for (int i = 0; i < mesh->getVertices().size(); i++)
		{
			auto originalVertex = _originalVertices[i];
			float waveOffset = CalculateWaveOffset(originalVertex.Position->X, originalVertex.Position->Z, _waveTime);
			_vertexOffsets[i] = System::Numerics::Vector3(0, waveOffset * VERTEX_WAVE_HEIGHT, 0);
		}

		// Smooth out vertex offsets for each triangle
		for (auto triangle : *mesh->getTriangles())
		{
			for (int i = 0; i < triangle.VertexIndex.size(); i++)
			{
				if (triangle.VertexIndex[i] < 0)
				{
					continue;
				}

				System::Numerics::Vector3 avgOffset = System::Numerics::Vector3::Zero;
				int validNeighbors = 0;
				for (int j = 0; j < triangle.VertexIndex.size(); j++)
				{
					if (triangle.VertexIndex[j] >= 0)
					{
						avgOffset += _vertexOffsets[triangle.VertexIndex[j]];
						validNeighbors++;
					}
				}
				if (validNeighbors > 0)
				{
					avgOffset /= validNeighbors;
					int vertexIdx = triangle.VertexIndex[i];
					_vertexOffsets[vertexIdx] = System::Numerics::Vector3::Lerp(_vertexOffsets[vertexIdx], avgOffset, 0.5f);
				}
			}
		}

		// Update vertex positions using the calculated offsets
		for (int i = 0; i < mesh->getVertices().size(); i++)
		{
			auto originalVertex = _originalVertices[i];
			auto vertex = originalVertex;
			vertex.Position = originalVertex.Position + _vertexOffsets[i];
			mesh->getVertices()[i] = vertex;
		}

		// Update texture coordinates – apply scrolling and wave offset only to V coordinate (upward movement)
		for (auto triangle : *mesh->getTriangles())
		{
			for (int i = 0; i < triangle.TexCoordIndex.size(); i++)
			{
				if (triangle.TexCoordIndex[i] < 0)
				{
					continue;
				}

				int texCoordIdx = triangle.TexCoordIndex[i];
				int vertexIdx = triangle.VertexIndex[i];

				if (texCoordIdx >= 0 && texCoordIdx < mesh->getTexCoords().size() && vertexIdx >= 0 && vertexIdx < mesh->getVertices().size())
				{
					auto originalTexCoord = _originalTexCoords[texCoordIdx];
					auto texCoord = originalTexCoord;

					// Calculate a positive UV offset (only upward motion) with reduced amplitude
					float uvOffset = std::abs(_vertexOffsets[vertexIdx].Y / VERTEX_WAVE_HEIGHT) * WAVE_AMPLITUDE;
					texCoord.U = originalTexCoord.U; // U remains unchanged
					texCoord.V = originalTexCoord.V + _currentOffset + uvOffset;
					mesh->getTexCoords()[texCoordIdx] = texCoord;
				}
			}
		}

		InvalidateBuffers();
	}

	void WaterPortalObject::Draw(GameTime *gameTime)
	{
		// Set the sampler state to LinearWrap to ensure the texture loops correctly
		getGraphicsDevice()->SamplerStates[0] = SamplerState::LinearWrap;

		// Adjust alpha based on wave time for additional water effect
		setAlpha(0.4f + static_cast<float>(std::abs(std::sin(_waveTime * WAVE_FREQUENCY * 0.3f))) * 0.2f);
		ModelObject::Draw(gameTime);
	}
}
