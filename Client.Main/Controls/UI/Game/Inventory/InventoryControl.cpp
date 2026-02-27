//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "InventoryControl.h"
#include "InventoryItem.h"
#include "PickedItemRenderer.h"
#include "../../../../MuGame.h"
#include "../../../../Constants.h"
#include "ItemDefinition.h"
#include "../Vault/VaultControl.h"
#include "../Trade/TradeControl.h"
#include "../NpcShop/NpcShopControl.h"
#include "../../../../Core/Utilities/ItemPriceCalculator.h"
#include "../ChaosMix/ChaosMixControl.h"
#include "../../../WalkableWorldControl.h"
#include "../../MessageWindow.h"
#include "../../RequestDialog.h"
#include "BmdPreviewRenderer.h"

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

const std::wstring InventoryControl::LayoutJsonResource = L"Client.Main.Controls.UI.Game.Layouts.InventoryLayout.json";
const std::wstring InventoryControl::TextureRectJsonResource = L"Client.Main.Controls.UI.Game.Layouts.InventoryRect.json";
const std::wstring InventoryControl::LayoutTexturePath = L"Interface/GFx/NpcShop_I3.ozd";
const std::vector<std::wstring> InventoryControl::s_inventoryTexturePaths = {L"Interface/newui_item_box.tga", L"Interface/newui_item_table01(L).tga", L"Interface/newui_item_table01(R).tga", L"Interface/newui_item_table02(L).tga", L"Interface/newui_item_table02(R).tga", L"Interface/newui_item_table03(Up).tga", L"Interface/newui_item_table03(Dw).tga", L"Interface/newui_item_table03(L).tga", L"Interface/newui_item_table03(R).tga", L"Interface/newui_msgbox_back.jpg"};
Color *const InventoryControl::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const InventoryControl::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const InventoryControl::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const InventoryControl::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const InventoryControl::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const InventoryControl::Theme::Accent = new Color(212, 175, 85);
Color *const InventoryControl::Theme::AccentBright = new Color(255, 215, 120);
Color *const InventoryControl::Theme::AccentDim = new Color(140, 115, 55);
Color *const InventoryControl::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const InventoryControl::Theme::Secondary = new Color(90, 140, 200);
Color *const InventoryControl::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const InventoryControl::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const InventoryControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const InventoryControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const InventoryControl::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const InventoryControl::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const InventoryControl::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const InventoryControl::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const InventoryControl::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const InventoryControl::Theme::GlowNormal = new Color(150, 150, 150, 25);
Color *const InventoryControl::Theme::GlowMagic = new Color(100, 150, 255, 50);
Color *const InventoryControl::Theme::GlowExcellent = new Color(120, 255, 120, 60);
Color *const InventoryControl::Theme::GlowAncient = new Color(80, 200, 255, 70);
Color *const InventoryControl::Theme::GlowLegendary = new Color(255, 180, 80, 70);
Color *const InventoryControl::Theme::TextWhite = new Color(240, 240, 245);
Color *const InventoryControl::Theme::TextGold = new Color(255, 220, 130);
Color *const InventoryControl::Theme::TextGray = new Color(160, 165, 175);
Color *const InventoryControl::Theme::TextDark = new Color(100, 105, 115);
Color *const InventoryControl::Theme::Success = new Color(80, 200, 120);
Color *const InventoryControl::Theme::Warning = new Color(240, 180, 60);
Color *const InventoryControl::Theme::Danger = new Color(220, 80, 80);
const ItemGlowPalette InventoryControl::GlowPalette = ItemGlowPalette(Theme::GlowNormal, Theme::GlowMagic, Theme::GlowExcellent, Theme::GlowAncient, Theme::GlowLegendary);

	std::wstring InventoryControl::LayoutInfo::getName() const
	init;
}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public float ScreenX
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public float ScreenY
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public int Width
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public int Height
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public int Z
	//			{
	//				get;
	//				init;
	//			}
			}

		private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: private readonly struct TextureRectData
			class TextureRectData
			{
			public:
std::wstring getName() const;

	std::wstring InventoryControl::LayoutInfo::TextureRectData::getName() const
				init;
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			public int X
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			public int Y
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			public int Width
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			public int Height
	//			{
	//				get;
	//				init;
	//			}
			}

	private:
		class EquipSlotLayout final
		{
		public:
			EquipSlotLayout(unsigned char slot, Rectangle *rect, Point *size, const std::wstring &label, bool accentRed = false);

	InventoryControl::LayoutInfo::TextureRectData::EquipSlotLayout::EquipSlotLayout(unsigned char slot, Rectangle *rect, Point *size, const std::wstring &label, bool accentRed)
	{
		Slot = slot;
		Rect = rect;
		Size = size;
		Label = label;
		AccentRed = accentRed;
	}

	unsigned char InventoryControl::LayoutInfo::TextureRectData::EquipSlotLayout::getSlot() const
	{
		return Slot;
	}

	Rectangle *InventoryControl::LayoutInfo::TextureRectData::EquipSlotLayout::getRect() const
	{
		return Rect;
	}

	Point *InventoryControl::LayoutInfo::TextureRectData::EquipSlotLayout::getSize() const
	{
		return Size;
	}

	std::wstring InventoryControl::LayoutInfo::TextureRectData::EquipSlotLayout::getLabel() const
	{
		return Label;
	}

	bool InventoryControl::LayoutInfo::TextureRectData::EquipSlotLayout::getAccentRed() const
	{
		return AccentRed;
	}

	InventoryControl::LayoutInfo::TextureRectData::InventoryTextEntry::InventoryTextEntry(Vector2 *basePosition, float fontScale, Color *color, TextAlignment alignment)
	{
		BasePosition = basePosition;
		FontScale = fontScale;
		Color = color;
		Alignment = alignment;
	}

	Vector2 *InventoryControl::LayoutInfo::TextureRectData::InventoryTextEntry::getBasePosition() const
	{
		return BasePosition;
	}

	float InventoryControl::LayoutInfo::TextureRectData::InventoryTextEntry::getFontScale() const
	{
		return FontScale;
	}

	Color *InventoryControl::LayoutInfo::TextureRectData::InventoryTextEntry::getColor() const
	{
		return Color;
	}

	void InventoryControl::LayoutInfo::TextureRectData::InventoryTextEntry::setColor(Color *value)
	{
		Color = value;
	}

	TextAlignment InventoryControl::LayoutInfo::TextureRectData::InventoryTextEntry::getAlignment() const
	{
		return Alignment;
	}

	std::wstring InventoryControl::LayoutInfo::TextureRectData::InventoryTextEntry::getText() const
	{
		return Text;
	}

	void InventoryControl::LayoutInfo::TextureRectData::InventoryTextEntry::setText(const std::wstring &value)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
