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
#include <stdexcept>
#include <functional>
#include <optional>
#include <mutex>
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
using namespace Client::Main::Networking;
using namespace Client::Main::Models;
using namespace Client::Main::Helpers;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Controls::UI::Game::Trade
{
	/// <summary>
	/// Player-to-player trade window with two 8x4 grids (partner + player).
	/// </summary>
	class TradeControl : public UIControl
	{
		// ═══════════════════════════════════════════════════════════════
		// WINDOW DIMENSIONS
		// ═══════════════════════════════════════════════════════════════
	private:
		static constexpr int WINDOW_WIDTH = 396;
		static constexpr int WINDOW_HEIGHT = 650;

		static constexpr int HEADER_HEIGHT = 52;
		static constexpr int PARTNER_INFO_HEIGHT = 30;
		static constexpr int GRID_PADDING = 10;
		static constexpr int WINDOW_MARGIN = 12;
		static constexpr int MONEY_INPUT_HEIGHT = 32;
		static constexpr int TRADE_BUTTON_HEIGHT = 48;
		static constexpr int DIVIDER_HEIGHT = 30;

		static constexpr int TRADE_COLUMNS = 8;
		static constexpr int TRADE_ROWS = 4;
		static constexpr int TRADE_SQUARE_WIDTH = 34;
		static constexpr int TRADE_SQUARE_HEIGHT = 34;
		// Matches the original client behavior (~150 frames @ 60fps).
		static constexpr int TRADE_RED_SECONDS = 3;

		static const int GRID_WIDTH = TRADE_COLUMNS * TRADE_SQUARE_WIDTH;
		static const int GRID_HEIGHT = TRADE_ROWS * TRADE_SQUARE_HEIGHT;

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

			static Color *const Secondary;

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

			static Color *const Success;
			static Color *const Warning;
			static Color *const Danger;

			// Level-based partner name colors
			static Color *const LevelRed; // 1-49
			static Color *const LevelOrange; // 50-99
			static Color *const LevelGreen; // 100-199
			static Color *const LevelWhite; // 200+
		};

	private:
		static const ItemGlowPalette GlowPalette;

		// ═══════════════════════════════════════════════════════════════
		// FIELDS
		// ═══════════════════════════════════════════════════════════════
		static TradeControl *_instance;

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<InventoryItem> _partnerItems = new();
		std::vector<InventoryItem*> _partnerItems = std::vector<InventoryItem*>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<InventoryItem> _myItems = new();
		std::vector<InventoryItem*> _myItems = std::vector<InventoryItem*>();
//C# TO C++ CONVERTER NOTE: The following call to the 'RectangularVectors' helper class reproduces the rectangular array initialization that is automatic in C#:
//ORIGINAL LINE: private InventoryItem[,] _partnerGrid = new InventoryItem[TRADE_COLUMNS, TRADE_ROWS];
		std::vector<std::vector<InventoryItem*>> _partnerGrid = RectangularVectors::RectangularInventoryItemVector(TRADE_COLUMNS, TRADE_ROWS);
//C# TO C++ CONVERTER NOTE: The following call to the 'RectangularVectors' helper class reproduces the rectangular array initialization that is automatic in C#:
//ORIGINAL LINE: private InventoryItem[,] _myGrid = new InventoryItem[TRADE_COLUMNS, TRADE_ROWS];
		std::vector<std::vector<InventoryItem*>> _myGrid = RectangularVectors::RectangularInventoryItemVector(TRADE_COLUMNS, TRADE_ROWS);

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<string, Texture2D> _itemTextureCache = new(StringComparer.OrdinalIgnoreCase);
		std::unordered_map<std::wstring, Texture2D*> _itemTextureCache = std::unordered_map<std::wstring, Texture2D*>(StringComparer::OrdinalIgnoreCase);
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<(InventoryItem item, int width, int height, bool animated), Texture2D> _bmdPreviewCache = new();
		std::unordered_map<(InventoryItem item, int width, int height, bool animated)*, Texture2D*> _bmdPreviewCache = std::unordered_map<(InventoryItem item, int width, int height, bool animated)*, Texture2D*>();

		Rectangle *_headerRect;
		Rectangle *_partnerInfoRect;
		Rectangle *_partnerGridFrameRect;
		Rectangle *_partnerGridRect;
		Rectangle *_partnerMoneyRect;
		Rectangle *_dividerRect;
		Rectangle *_myInfoRect;
		Rectangle *_myGridFrameRect;
		Rectangle *_myGridRect;
		Rectangle *_myMoneyInputRect;
		Rectangle *_tradeButtonRect;
		Rectangle *_closeButtonRect;

		RenderTarget2D *_staticSurface;
		bool _staticSurfaceDirty = true;

		SpriteFont *_font;
		CharacterState *_characterState;
		NetworkManager *const _networkManager;
		ILogger<TradeControl*> *const _logger;

		InventoryItem *_hoveredItem;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
