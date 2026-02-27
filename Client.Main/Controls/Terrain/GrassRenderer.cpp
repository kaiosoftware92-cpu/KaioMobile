//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "GrassRenderer.h"
#include "TerrainData.h"
#include "TerrainPhysics.h"
#include "TerrainLightManager.h"
#include "WindSimulator.h"
#include "../../Constants.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Content;

namespace Client::Main::Controls::Terrain
{

const float GrassRenderer::Cos45 = 0.70710678f;
const float GrassRenderer::Sin45 = 0.70710678f;

	float GrassRenderer::getGrassBrightness() const
	{
		return GrassBrightness;
	}

	void GrassRenderer::setGrassBrightness(float value)
	{
		GrassBrightness = value;
	}

	int GrassRenderer::getFlushes() const
	{
		return Flushes;
	}

	void GrassRenderer::setFlushes(int value)
	{
		Flushes = value;
	}

	int GrassRenderer::getDrawnTriangles() const
	{
		return DrawnTriangles;
	}

	void GrassRenderer::setDrawnTriangles(int value)
	{
		DrawnTriangles = value;
	}

	GrassRenderer::GrassRenderer(GraphicsDevice *graphicsDevice, TerrainData *data, TerrainPhysics *physics, WindSimulator *wind, TerrainLightManager *lightManager) : _graphicsDevice(graphicsDevice), _data(data), _physics(physics), _lightManager(lightManager), _wind(wind)
	{
	}

std::unordered_set<std::wstring> GrassRenderer::_premultipliedOnce(StringComparer::OrdinalIgnoreCase);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async void LoadContent(short worldIndex)
	void GrassRenderer::LoadContent(short worldIndex)
	{
		if (Constants::DRAW_GRASS)
		{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//				string textureFile = worldIndex switch
	//				{
	//					3 => "TileGrass02.ozt", // Devias
	//					_ => "TileGrass01.ozt"
	//				};

			_grassSpritePath = FileSystem::combine(StringHelper::formatSimple(L"World{0}", worldIndex), textureFile);
			try
			{
				// Load texture immediately
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				_grassSpriteTexture = await TextureLoader::getInstance()->PrepareAndGetTexture(_grassSpritePath);
				if (_grassSpriteTexture != nullptr)
				{
					// Important: do premultiply only once per texture asset
					bool doPremul = false;
					{
						std::scoped_lock<std::mutex> lock(_premulLock);
						if (!std::find(_premultipliedOnce.begin(), _premultipliedOnce.end(), _grassSpritePath) != _premultipliedOnce.end())
						{
							_premultipliedOnce.insert(_grassSpritePath);
							doPremul = true;
						}
					}
					if (doPremul)
					{
						PremultiplyAlpha(_grassSpriteTexture);
					}
					_texReady = true;
				}
				else
				{
					std::wcout << StringHelper::formatSimple(L"Warning: Could not load grass sprite texture yet (queued): {0}", _grassSpritePath) << std::endl;
				}
			}
			catch (const std::runtime_error &ex)
			{
				std::wcout << StringHelper::formatSimple(L"Error loading grass sprite texture '{0}': {1}", _grassSpritePath, ex.what()) << std::endl;
			}
			// Use a dedicated effect instance to avoid state interference
			_grassEffect = new AlphaTestEffect(_graphicsDevice);
		}
	}

	void GrassRenderer::EnsureContentLoaded(short worldIndex)
	{
		if (Constants::DRAW_GRASS && !_texReady)
		{
			LoadContent(worldIndex);
		}
	}

	void GrassRenderer::ResetMetrics()
	{
		setFlushes(0);
		setDrawnTriangles(0);
	}

	void GrassRenderer::RenderGrassForTile(int xi, int yi, float xf, float yf, float lodFactor, short worldIndex)
	{
		if (!Constants::DRAW_GRASS || worldIndex == 11 || !_texReady)
		{
			return;
		}

		// Be robust with LOD: when rendering a super-tile (lodFactor > 1),
		// check underlying sub-tiles instead of a single top-left sample.
		if (!IsGrassAllowedForTile(xi, yi, lodFactor))
		{
			return;
		}

		auto camPos = Camera::getInstance()->getPosition();
		float tileCx = (xf + 0.5f * lodFactor) * Constants::TERRAIN_SCALE;
		float tileCy = (yf + 0.5f * lodFactor) * Constants::TERRAIN_SCALE;
		float dx = camPos->X - tileCx, dy = camPos->Y - tileCy;
		float distSq = dx * dx + dy * dy;

		int grassPerTile = GrassCount(distSq, lodFactor);
		if (grassPerTile == 0)
		{
			return;
		}

		grassPerTile = AdjustGrassCountForScreenSize(distSq, lodFactor, grassPerTile);
		if (grassPerTile == 0)
		{
			return;
		}

		int terrainIndex = yi * Constants::TERRAIN_SIZE + xi;
		auto staticLight = terrainIndex < _data->getFinalLightMap().size() ? _data->getFinalLightMap()[terrainIndex] : Color::White;
		float windBase = _wind->GetWindValue(xi, yi);

		// Calculate dynamic light once per tile (tile center), but only for near grass.
		// Farther away, the extra CPU work is not worth the visual benefit.
		Vector3 *dynTile = Vector3::Zero;
		if (Constants::ENABLE_DYNAMIC_LIGHTS && distSq < GrassNearSq)
		{
			Vector2 tempVar(tileCx, tileCy);
			dynTile = _lightManager->EvaluateDynamicLight(&tempVar);
		}
		auto combined = new Vector3(staticLight->R, staticLight->G, staticLight->B) + dynTile;
		Vector3 tempVar2(255.0f);
		combined = Vector3::Clamp(combined, Vector3::Zero, &tempVar2);
		auto tileLight = new Color(static_cast<unsigned char>(MathF::Min(combined->X * getGrassBrightness(), 255.0f)), static_cast<unsigned char>(MathF::Min(combined->Y * getGrassBrightness(), 255.0f)), static_cast<unsigned char>(MathF::Min(combined->Z * getGrassBrightness(), 255.0f)));

		constexpr float GrassUWidth = 0.30f;
		constexpr float ScaleMin = 1.0f;
		constexpr float RotJitterDeg = 90.0f;
		constexpr float HeightOffset = 55.0f;

		// Optimization: Pre-calculate common values
		constexpr float windRadians = 0.35f;
		float windZBase = MathHelper::ToRadians(windBase * windRadians);

		for (int i = 0; i < grassPerTile; i++)
		{
			// Use cached random values for better performance
			float u0 = PseudoRandom(xi, yi, 123 + i) * (1.0f - GrassUWidth);
			float u1 = u0 + GrassUWidth;
			float halfUV = GrassUWidth * 0.5f;
			float maxOffset = 0.5f - halfUV;

			float rx = (PseudoRandom(xi, yi, 17 + i) * 2.0f - 1.0f) * maxOffset;
			float ry = (PseudoRandom(xi, yi, 91 + i) * 2.0f - 1.0f) * maxOffset;

			float worldX = (xf + 0.5f * lodFactor + rx * lodFactor) * Constants::TERRAIN_SCALE;
			float worldY = (yf + 0.5f * lodFactor + ry * lodFactor) * Constants::TERRAIN_SCALE;
			float h = _physics->RequestTerrainHeight(worldX, worldY);

			float scale = MathHelper::Lerp(ScaleMin, GrassScaleMax, PseudoRandom(xi, yi, 33 + i));
			float jitter = MathHelper::ToRadians((PseudoRandom(xi, yi, 57 + i) - 0.5f) * 2.0f * RotJitterDeg);
			float windZ = windZBase + jitter;

			// Keep grass size roughly constant across LODs: compensate by 1/lodFactor
			float sizeFactor = scale / MathF::Max(1.0f, lodFactor);

			Vector3 tempVar3(worldX, worldY, h + HeightOffset);
			RenderGrassQuad(&tempVar3, sizeFactor, windZ, tileLight, u0, u1);
		}

//C# TO C++ CONVERTER TODO TASK: A 'delete tileLight' statement was not added since tileLight was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete combined' statement was not added since combined was passed to a method or constructor. Handle memory management manually.
	}

	bool GrassRenderer::IsGrassAllowedForTile(int xi, int yi, float lodFactor)
	{
		unsigned char baseTex = _physics->GetBaseTextureIndexAt(xi, yi);
		return GrassTextureIndices->Contains(baseTex);
	}

	void GrassRenderer::RenderGrassQuad(Vector3 *position, float lodFactor, float windRotationZ, Color *lightColor, float u0, float u1)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
