#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../../IUiTexturePreloadable.h"
#include "../../UIControl.h"
#include "../DynamicLayoutControl.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <optional>
#include "stringhelper.h"
#include "stringbuilder.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::Game::Inventory { class InventoryTextEntry; }
class InventoryItem;
namespace Client::Main::Controls::UI::Game::Inventory { class PickedItemRenderer; }
namespace Client::Main::Controls::UI::Game { class LayoutInfo; }
namespace Client::Main::Controls::UI::Game { class TextureRectData; }
namespace Client::Main::Controls::UI::Game::Inventory { class TextureRectData; }
namespace Client::Main::Controls::UI::Game::Inventory { class EquipSlotLayout; }

using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controls::UI::Game::Common;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Models;
using namespace Client::Main::Networking;
using namespace Client::Main::Helpers;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets;
using namespace Client::Main::Controls::UI;

namespace Client::Main::Controls::UI::Game::Inventory
{
	class InventoryControl : public UIControl, public IUiTexturePreloadable
	{
	private:
		static const std::wstring LayoutJsonResource;
		static const std::wstring TextureRectJsonResource;
		static const std::wstring LayoutTexturePath;

		static const std::vector<std::wstring> s_inventoryTexturePaths;

		// ═══════════════════════════════════════════════════════════════
		// WINDOW DIMENSIONS - REDESIGNED
		// ═══════════════════════════════════════════════════════════════
		static constexpr int WINDOW_WIDTH = 396;
		static constexpr int WINDOW_HEIGHT = 700;

		static constexpr int HEADER_HEIGHT = 52;
		static constexpr int SECTION_SPACING = 16;
		static constexpr int PANEL_PADDING = 12;
		static constexpr int EQUIP_SECTION_HEIGHT = 270;

	public:
		static constexpr int INVENTORY_SQUARE_WIDTH = 34;
		static constexpr int INVENTORY_SQUARE_HEIGHT = 34;

		static constexpr int Columns = 8;
		static constexpr int Rows = 8;
		static constexpr int InventorySlotOffsetConstant = 12;

		// ═══════════════════════════════════════════════════════════════
		// MODERN DARK THEME
		// ═══════════════════════════════════════════════════════════════
	private:
		class Theme final
		{
			// Background layers
		public:
			static Color *const BgDarkest;
			static Color *const BgDark;
			static Color *const BgMid;
			static Color *const BgLight;
			static Color *const BgLighter;

			// Accent - Warm Gold
			static Color *const Accent;
			static Color *const AccentBright;
			static Color *const AccentDim;
			static Color *const AccentGlow;

			// Secondary accent - Cool Blue
			static Color *const Secondary;
			static Color *const SecondaryBright;
			static Color *const SecondaryDim;

			// Borders
			static Color *const BorderOuter;
			static Color *const BorderInner;
			static Color *const BorderHighlight;

			// Slots
			static Color *const SlotBg;
			static Color *const SlotBorder;
			static Color *const SlotHover;
			static Color *const SlotSelected;

			// Item rarity glow
			static Color *const GlowNormal;
			static Color *const GlowMagic;
			static Color *const GlowExcellent;
			static Color *const GlowAncient;
			static Color *const GlowLegendary;

			// Text
			static Color *const TextWhite;
			static Color *const TextGold;
			static Color *const TextGray;
			static Color *const TextDark;

			// Status colors
			static Color *const Success;
			static Color *const Warning;
			static Color *const Danger;
		};

	private:
		static const ItemGlowPalette GlowPalette;

	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: private readonly struct LayoutInfo
		class LayoutInfo
		{
		public:
			std::wstring getName() const;

			unsigned char getSlot() const;
			Rectangle *getRect() const;
			Point *getSize() const;
			std::wstring getLabel() const;
			bool getAccentRed() const;

	private:
		enum class TextAlignment
		{
			Left,
			Center,
			Right
		};


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
