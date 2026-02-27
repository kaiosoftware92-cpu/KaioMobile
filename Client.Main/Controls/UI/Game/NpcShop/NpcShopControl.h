#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../../UIControl.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <optional>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class InventoryItem;

using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controls::UI::Game::Common;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Models;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Game
{
	class NpcShopControl : public UIControl
	{
		// ═══════════════════════════════════════════════════════════════
		// SHOP MODE
		// ═══════════════════════════════════════════════════════════════
	public:
		enum class ShopMode
		{
			BuyAndSell = 1,
			Repair = 2
		};

		// ═══════════════════════════════════════════════════════════════
		// WINDOW DIMENSIONS
		// ═══════════════════════════════════════════════════════════════
	private:
		static constexpr int SHOP_COLUMNS = 8;
		static constexpr int SHOP_ROWS = 15;
		static constexpr int SHOP_SQUARE_WIDTH = 32;
		static constexpr int SHOP_SQUARE_HEIGHT = 32;

		static constexpr int HEADER_HEIGHT = 46;
		static constexpr int SECTION_HEADER_HEIGHT = 22;
		static constexpr int GRID_PADDING = 10;
		static constexpr int BUTTON_AREA_HEIGHT = 40;
		static constexpr int FOOTER_HEIGHT = 46;
		static constexpr int WINDOW_MARGIN = 12;

		static const int GRID_WIDTH = SHOP_COLUMNS * SHOP_SQUARE_WIDTH;
		static const int GRID_HEIGHT = SHOP_ROWS * SHOP_SQUARE_HEIGHT;
		static const int WINDOW_WIDTH = GRID_WIDTH + GRID_PADDING * 2 + WINDOW_MARGIN * 2;
		int getWindowHeight() const;

		// ═══════════════════════════════════════════════════════════════
		// MODERN DARK THEME
		// ═══════════════════════════════════════════════════════════════
	private:
		class Theme final
		{
		public:
			static Color *const BgDarkest;
			static Color *const BgDark;
			static Color *const BgMid;
			static Color *const BgLight;

			static Color *const Accent;
			static Color *const AccentBright;
			static Color *const AccentDim;
			static Color *const AccentGlow;

			static Color *const BorderOuter;
			static Color *const BorderInner;
			static Color *const BorderHighlight;

			static Color *const SlotBg;
			static Color *const SlotBorder;
			static Color *const SlotHover;
			static Color *const SlotSelected;

			static Color *const GlowNormal;
			static Color *const GlowMagic;
			static Color *const GlowExcellent;
			static Color *const GlowAncient;
			static Color *const GlowLegendary;

			static Color *const TextWhite;
			static Color *const TextGold;
			static Color *const TextGray;
		};

	private:
		static const ItemGlowPalette GlowPalette;

		static NpcShopControl *_instance;

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<InventoryItem> _items = new();
		std::vector<InventoryItem*> _items = std::vector<InventoryItem*>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<string, Texture2D> _itemTextureCache = new(StringComparer.OrdinalIgnoreCase);
		std::unordered_map<std::wstring, Texture2D*> _itemTextureCache = std::unordered_map<std::wstring, Texture2D*>(StringComparer::OrdinalIgnoreCase);
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<(InventoryItem item, int width, int height, bool animated), Texture2D> _bmdPreviewCache = new();
		std::unordered_map<(InventoryItem item, int width, int height, bool animated)*, Texture2D*> _bmdPreviewCache = std::unordered_map<(InventoryItem item, int width, int height, bool animated)*, Texture2D*>();

		Rectangle *_headerRect;
		Rectangle *_gridRect;
		Rectangle *_gridFrameRect;
		Rectangle *_buttonAreaRect;
		Rectangle *_footerRect;
		Rectangle *_closeButtonRect;
		Rectangle *_repairButtonRect;
		Rectangle *_repairAllButtonRect;
		bool _repairButtonHovered = false;
		bool _repairAllButtonHovered = false;

		RenderTarget2D *_staticSurface;
		bool _staticSurfaceDirty = true;

		SpriteFont *_font;
		CharacterState *_characterState;

		InventoryItem *_hoveredItem;
		Point *_hoveredSlot = new Point(-1, -1);
		GameTime *_currentGameTime;

		bool _wasVisible = false;
		bool _closeRequestSent = false;
		bool _closeHovered = false;
		bool _pendingShow = false;
		bool _warmupComplete = false;

		// Drag support
		bool _isDragging = false;
		Point *_dragOffset;
		DateTime _lastClickTime = DateTime::MinValue;

		// Repair mode
		ShopMode _shopMode = ShopMode::BuyAndSell;
		bool _isRepairShop = false;

		NpcShopControl();

	public:

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
