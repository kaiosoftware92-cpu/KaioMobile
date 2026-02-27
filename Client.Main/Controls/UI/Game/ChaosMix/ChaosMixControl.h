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
#include <cctype>
#include <stdexcept>
#include <optional>
#include "stringhelper.h"
#include "stringbuilder.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class InventoryItem;

using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controls::UI::Game::Common;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Helpers;
using namespace Client::Main::Networking;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ClientToServer;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Controls::UI::Game
{
	class ChaosMixControl : public UIControl
	{
		// ═══════════════════════════════════════════════════════════════
		// WINDOW DIMENSIONS
		// ═══════════════════════════════════════════════════════════════
	public:
		static constexpr int Columns = 8;
		static constexpr int Rows = 4;
	private:
		static constexpr int SLOT_WIDTH = 34;
		static constexpr int SLOT_HEIGHT = 34;

		static constexpr int HEADER_HEIGHT = 52;
		static constexpr int SECTION_HEADER_HEIGHT = 22;
		static constexpr int GRID_PADDING = 10;
		static constexpr int INFO_PANEL_HEIGHT = 170;
		static constexpr int BUTTON_AREA_HEIGHT = 44;
		static constexpr int WINDOW_MARGIN = 12;
		static constexpr int SECTION_SPACING = 10;

		static const int GRID_WIDTH = Columns * SLOT_WIDTH;
		static const int GRID_HEIGHT = Rows * SLOT_HEIGHT;
		static const int WINDOW_WIDTH = GRID_WIDTH + GRID_PADDING * 2 + WINDOW_MARGIN * 2;

		// ═══════════════════════════════════════════════════════════════
		// MODERN DARK THEME (muonline-ui-design skill)
		// ═══════════════════════════════════════════════════════════════
	private:
		class Theme final
		{
		public:
			static Color *const BgDarkest;
			static Color *const BgDark;
			static Color *const BgMid;
			static Color *const BgLight;
			static Color *const BgLighter;

			static Color *const Accent;
			static Color *const AccentBright;
			static Color *const AccentDim;
			static Color *const AccentGlow;

			static Color *const Secondary;
			static Color *const SecondaryBright;
			static Color *const SecondaryDim;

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
			static Color *const TextDark;

			static Color *const Success;
			static Color *const Warning;
			static Color *const Danger;
		};

	private:
		static const ItemGlowPalette GlowPalette;

		static ChaosMixControl *_instance;

		NetworkManager *const _networkManager;
		ILogger<ChaosMixControl*> *const _logger;
		CharacterState *_characterState;

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<InventoryItem> _items = new();
		std::vector<InventoryItem*> _items = std::vector<InventoryItem*>();
//C# TO C++ CONVERTER NOTE: The following call to the 'RectangularVectors' helper class reproduces the rectangular array initialization that is automatic in C#:
//ORIGINAL LINE: private InventoryItem[,] _itemGrid = new InventoryItem[Columns, Rows];
		std::vector<std::vector<InventoryItem*>> _itemGrid = RectangularVectors::RectangularInventoryItemVector(Columns, Rows);

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<string, Texture2D> _itemTextureCache = new(StringComparer.OrdinalIgnoreCase);
		std::unordered_map<std::wstring, Texture2D*> _itemTextureCache = std::unordered_map<std::wstring, Texture2D*>(StringComparer::OrdinalIgnoreCase);
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<(InventoryItem item, int width, int height, bool animated), Texture2D> _bmdPreviewCache = new();
		std::unordered_map<(InventoryItem item, int width, int height, bool animated)*, Texture2D*> _bmdPreviewCache = std::unordered_map<(InventoryItem item, int width, int height, bool animated)*, Texture2D*>();

		RenderTarget2D *_staticSurface;
		bool _staticSurfaceDirty = true;

		SpriteFont *_font;

		Rectangle *_headerRect;
		Rectangle *_gridFrameRect;
		Rectangle *_gridRect;
		Rectangle *_infoRect;
		Rectangle *_mixButtonRect;
		Rectangle *_closeButtonRect;

		bool _closeHovered = false;
		bool _mixHovered = false;

		bool _isDraggingWindow = false;
		Point *_windowDragOffset;
		DateTime _lastClickTime = DateTime::MinValue;

		InventoryItem *_hoveredItem;
		Point *_hoveredSlot = new Point(-1, -1);
		Point *_pendingDropSlot = new Point(-1, -1);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
