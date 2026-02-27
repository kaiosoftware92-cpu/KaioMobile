#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <deque>
#include <algorithm>
#include <iostream>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <any>
#include "exceptionhelper.h"
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class InventoryItem;
namespace Client::Main::Controls::UI::Game::Inventory { class ItemDefinition; }
namespace Client::Data::BMD { class BMDTextureMesh; }
namespace Client::Data::BMD { class BMDTextureBone; }

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;

namespace Client::Main::Controls::UI::Game::Inventory
{
	/// <summary>
	/// Utility for generating simple 3D previews of BMD models with proper BlendState support.
	/// </summary>
	class BmdPreviewRenderer final
	{
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: private readonly struct ItemRenderProperties
		class ItemRenderProperties
		{
		private:
			int Level = 0;
			bool IsExcellent = false;
			bool IsAncient = false;

		public:
			static ItemRenderProperties getDefault();

			ItemRenderProperties(int level, bool isExcellent, bool isAncient);

			int getLevel() const;
			bool getIsExcellent() const;
			bool getIsAncient() const;

			bool getRequiresDistinctKey() const;
			bool getShouldUseItemMaterial() const;
			int getItemOptions() const;

			ItemRenderProperties() = default;
		};

	private:
		class PreviewCacheEntry final
		{
		private:
			RenderTarget2D *Texture;
			float LastUpdateTime = 0;
			bool RequiresAnimation = false;

		public:
			PreviewCacheEntry(RenderTarget2D *texture, float lastUpdateTime, bool requiresAnimation);

			RenderTarget2D *getTexture() const;
			void setTexture(RenderTarget2D *value);
			float getLastUpdateTime() const;
			void setLastUpdateTime(float value);
			bool getRequiresAnimation() const;
			void setRequiresAnimation(bool value);

			void UpdateTexture(RenderTarget2D *texture);

			~PreviewCacheEntry();
		};

	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Dictionary<string, PreviewCacheEntry> _cache = new();
		static std::unordered_map<std::wstring, PreviewCacheEntry*> _cache;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Dictionary<string, PreviewCacheEntry> _rotatingCache = new();
		static std::unordered_map<std::wstring, PreviewCacheEntry*> _rotatingCache;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Queue<string> _rotatingCacheKeys = new();
		static std::deque<std::wstring> _rotatingCacheKeys;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly HashSet<string> _failedRenders = new();
		static std::unordered_set<std::wstring> _failedRenders;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Dictionary<string, BlendState> _previewBlendStateCache = new();
		static std::unordered_map<std::wstring, BlendState*> _previewBlendStateCache;

		// Reusable buffer to avoid per-frame allocations in GetPreviewInternal
		static const std::vector<Vector3*> _transformedCornersBuffer;

		static constexpr int MaxRotatingCacheSize = 96;
		static constexpr float AnimatedUpdateInterval = 1.0f / 23.0f; // limit

		static ItemRenderProperties CreateRenderProperties(InventoryItem *item);

		static std::wstring BuildCacheKey(ItemDefinition *definition, int width, int height, float rotationAngle, ItemRenderProperties const props);

		static PreviewCacheEntry *GetCacheEntry(const std::wstring &key, bool isRotating);

		static void StoreCacheEntry(const std::wstring &key, PreviewCacheEntry *entry, bool isRotating);

		static float ResolveEffectTime(GameTime *gameTime);

	public:
		static Texture2D *GetPreview(ItemDefinition *definition, int width, int height, float rotationAngle = 0.0f);

		static Texture2D *GetPreview(InventoryItem *item, int width, int height, float rotationAngle = 0.0f);

		/// <summary>
		/// Tries to retrieve a cached preview without rendering a new one. Returns null if not cached.
		/// </summary>
		static Texture2D *TryGetCachedPreview(ItemDefinition *definition, int width, int height, float rotationAngle = 0.0f);

		static Texture2D *TryGetCachedPreview(InventoryItem *item, int width, int height, float rotationAngle = 0.0f);

		/// <summary>
		/// Creates an animated rotating preview for mouse hover effect
		/// </summary>
		static Texture2D *GetAnimatedPreview(ItemDefinition *definition, int width, int height, GameTime *gameTime);

		static Texture2D *GetAnimatedPreview(InventoryItem *item, int width, int height, GameTime *gameTime);

		/// <summary>
		/// Creates a smooth animated rotating preview for mouse hover effect (no angle rounding)
		/// </summary>
		static Texture2D *GetSmoothAnimatedPreview(ItemDefinition *definition, int width, int height, GameTime *gameTime);

		static Texture2D *GetSmoothAnimatedPreview(InventoryItem *item, int width, int height, GameTime *gameTime);

		/// <summary>
		/// Test function with more obvious rotation for debugging
		/// </summary>
		static Texture2D *GetTestRotatingPreview(ItemDefinition *definition, int width, int height, GameTime *gameTime);

		static Texture2D *GetTestRotatingPreview(InventoryItem *item, int width, int height, GameTime *gameTime);

		/// <summary>
		/// Smooth preview without any caching (for perfectly smooth animation)
		/// </summary>
		static Texture2D *GetSmoothRotatingPreview(ItemDefinition *definition, int width, int height, GameTime *gameTime);

		static Texture2D *GetSmoothRotatingPreview(InventoryItem *item, int width, int height, GameTime *gameTime);

		/// <summary>
		/// Retrieves a preview that allows item material shader animation to advance over time without requiring hover.
		/// </summary>
		static Texture2D *GetMaterialAnimatedPreview(InventoryItem *item, int width, int height, GameTime *gameTime);

	private:
		static float CalculateCachedRotationAngle(double totalSeconds, float speedDegreesPerSecond);

		static float CalculateRawRotationAngle(double totalSeconds, float speedDegreesPerSecond);

		static Texture2D *GetPreviewInternal(ItemDefinition *definition, int width, int height, float rotationAngle, ItemRenderProperties const props, GameTime *gameTime, bool useCache);

		static RenderTarget2D *Render(ItemDefinition *def, int width, int height, float rotationAngle, ItemRenderProperties const props, GameTime *gameTime, RenderTarget2D *target = nullptr);

		static std::vector<int> GetMeshRenderOrder(Client::Data::BMD::BMD *bmd);

		static void RenderMeshWithBlendState(GraphicsDevice *gd, BasicEffect *effect, Client::Data::BMD::BMD *bmd, int meshIdx, std::vector<Matrix*> &bones);

		static void RenderMeshWithItemMaterialPreview(GraphicsDevice *gd, Client::Data::BMD::BMD *bmd, int meshIdx, std::vector<Matrix*> &bones, Matrix *world, Matrix *view, Matrix *projection, Matrix *worldViewProjection, Vector3 *eyePosition, ItemRenderProperties const props, float shaderTime);

		static BlendState *GetBlendStateForMesh(Client::Data::BMD::BMDTextureMesh *mesh);

		static std::vector<Matrix*> BuildBoneMatrices(Client::Data::BMD::BMD *bmd, ItemDefinition *definition = nullptr);

		static Matrix *BuildSingleBoneMatrix(Client::Data::BMD::BMDTextureBone *bone, std::vector<Matrix*> &parentResults);

		static BoundingBox *ComputeBounds(Client::Data::BMD::BMD *bmd, std::vector<Matrix*> &bones);
	};

	class ItemOrientationHelper final
	{
	private:

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
