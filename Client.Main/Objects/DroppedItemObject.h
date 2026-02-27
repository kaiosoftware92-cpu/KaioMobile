#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#define _USE_MATH_DEFINES
#include "WorldObject.h"
#include "Client.Main.Objects.ModelObject.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <limits>
#include <stdexcept>
#include "stringhelper.h"
#include "stringbuilder.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Core::Utilities { class ItemDetails; }

using namespace Client::Main::Controllers; // GraphicsManager
using namespace Client::Main::Core::Models; // ScopeObject
using namespace Client::Main::Graphics;
using namespace Client::Main::Models; // MessageType
using namespace Client::Main::Networking::Services; // CharacterService
using namespace Client::Main::Controls::UI; // ChatLogWindow + LabelControl
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Extensions::Logging::Abstractions;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Helpers;
using namespace Client::Main::Content;
using namespace Client::Main::Scenes;
using namespace Client::Main::Objects::Effects;

namespace Client::Main::Objects
{
	/// <summary>
	/// Dropped item or Zen; the label disappears only when the server
	/// removes the object from scope.
	/// </summary>
	class DroppedItemObject : public WorldObject
	{
	private:
		std::wstring DisplayName;

		// ─────────────────── constants
		static constexpr float HeightOffset = 55.0f; // Item exactly at terrain level - model will be positioned above
		static constexpr float PickupRange = 300.0f;
		static constexpr float LabelOffsetZ = 10.0f;
		static constexpr int LabelPixelGap = 20;
		static constexpr float BoundingPadding = 2.0f; // Small padding for interaction
		static constexpr int MaxCoinModels = 30;
		static constexpr int RenderCullStartCount = 80;
		static constexpr int MaxRenderedModelsPerFrame = 220;
		static constexpr double FrameTimeMs = 1000.0 / 60.0; // ~16.67ms at 60 FPS, used for frame ID generation
		static constexpr float LabelVisibilityDistSq = 2000.0f * 2000.0f; // Squared distance for label visibility check

		// Per-tile stable selection to avoid flicker when many drops stack on the same tile.
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Dictionary<int, ushort> _tileSelectedRawId = new(512);
		static std::unordered_map<int, unsigned short> _tileSelectedRawId;
		static unsigned int _cullFrameId;
		static unsigned int _strideFrameId;
		static int _globalStride;

		// ─────────────────── deps / state
		ScopeObject *_scope;
		unsigned short _mainPlayerId = 0;
		CharacterService *_charSvc;
		ILogger<DroppedItemObject*> *_log;

		SpriteFont *_font;
		bool _pickedUp = false;
		ModelObject *_modelObj; // Optional 3D model when available
		ItemDefinition *_definition;
		bool _isMoney = false;
		Color *_labelColor;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<ModelObject> _coinModels = new List<ModelObject>();
		std::vector<ModelObject*> _coinModels = std::vector<ModelObject*>(); // Multiple coins for money piles
		DroppedItemShineEffect *_shineEffect;
		bool _renderVisualsThisFrame = true;
		unsigned int _cachedFrameId = 0;
		int _cachedTileKey = 0;

		// ─────────────────── public helpers
	public:
		virtual ~DroppedItemObject()
		{
			delete _scope;
			delete _charSvc;
			delete _log;
			delete _font;
			delete _modelObj;
			delete _definition;
			delete _labelColor;
			delete _shineEffect;
		}

		unsigned short getRawId() const;
		std::wstring getDisplayName() const;
		void setDisplayName(const std::wstring &value);

		// Pool
	private:
		static System::Collections::Concurrent::ConcurrentBag<DroppedItemObject*> *const _pool;

	public:
		static DroppedItemObject *Rent(ScopeObject *scope, unsigned short mainPlayerId, CharacterService *charSvc, ILogger<DroppedItemObject*> *logger = nullptr);

		void Recycle();

		// =====================================================================
		DroppedItemObject(ScopeObject *scope, unsigned short mainPlayerId, CharacterService *charSvc, ILogger<DroppedItemObject*> *logger = nullptr);

	private:
		void ResetFromScope(ScopeObject *scope, unsigned short mainPlayerId, CharacterService *charSvc, ILogger<DroppedItemObject*> *logger);

		// =====================================================================
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		// =====================================================================
		/// <summary>
		/// Positions the model so its lowest vertex touches the ground (parent's Z=0 in local space).
		/// Calculates bounding box directly from model geometry.
		/// </summary>
	private:
		void PositionModelOnGround(ModelObject *model);

		// =====================================================================
		/// <summary>
		/// Centers coin pile and fits bounding box for money drops.
		/// </summary>
		void RecenterCoinsAndFitBoundingBox();

		// =====================================================================
	public:
		void Update(GameTime *gameTime) override;

		// =====================================================================
		void Draw(GameTime *gameTime) override;

		// =====================================================================
		void DrawAfter(GameTime *gameTime) override;

		// =====================================================================
		void OnClick() override;

	private:
		std::wstring FormatItemDisplayName(const std::wstring &baseName, ItemDatabase::ItemDetails details);

		int CalculateCoinCount(unsigned int zenAmount);

		Color *GetLabelColor(ScopeObject *s, ItemDatabase::ItemDetails details);

	public:
		void DrawHoverName() override;

		void ResetPickupState();

	private:
		void AttachShineEffect();

	public:
		void DrawShineEffect(GameTime *gameTime);

	private:
		void UpdateCullSelection(GameTime *gameTime);

		bool ShouldRenderVisualsThisFrame();
	};

	// Minimal model subclass used for dropped items
	class DroppedItemModel : public ModelObject
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
