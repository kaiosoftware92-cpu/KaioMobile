//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "QuestDialogControl.h"
#include "../../../../MuGame.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Controls::UI::Game::Quest
{

Color *const QuestDialogControl::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const QuestDialogControl::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const QuestDialogControl::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const QuestDialogControl::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const QuestDialogControl::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const QuestDialogControl::Theme::Accent = new Color(212, 175, 85);
Color *const QuestDialogControl::Theme::AccentBright = new Color(255, 215, 120);
Color *const QuestDialogControl::Theme::AccentDim = new Color(140, 115, 55);
Color *const QuestDialogControl::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const QuestDialogControl::Theme::Secondary = new Color(90, 140, 200);
Color *const QuestDialogControl::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const QuestDialogControl::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const QuestDialogControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const QuestDialogControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const QuestDialogControl::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const QuestDialogControl::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const QuestDialogControl::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const QuestDialogControl::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const QuestDialogControl::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const QuestDialogControl::Theme::TextWhite = new Color(240, 240, 245);
Color *const QuestDialogControl::Theme::TextGold = new Color(255, 220, 130);
Color *const QuestDialogControl::Theme::TextGray = new Color(160, 165, 175);
Color *const QuestDialogControl::Theme::TextDark = new Color(100, 105, 115);
Color *const QuestDialogControl::Theme::Success = new Color(80, 200, 120);
Color *const QuestDialogControl::Theme::Warning = new Color(240, 180, 60);
Color *const QuestDialogControl::Theme::Danger = new Color(220, 80, 80);

	std::wstring QuestDialogControl::QuestRequirement::getLabel() const
	init;
}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public string CurrentValue
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public string RequiredValue
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public bool IsMet
	//			{
	//				get;
	//				init;
	//			}
			}

		public:
			class QuestItem final
			{
			public:
std::wstring getName() const;

	std::wstring QuestDialogControl::QuestRequirement::QuestItem::getName() const
				init;
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			public byte Group
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			public short Id
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			public int RequiredCount
	//			{
	//				get;
	//				init;
	//			} = 1;
			int CurrentCount {get;set;}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			public bool IsMet
	//			{
	//				get
	//				{
	//					return CurrentCount >= RequiredCount;
	//				}
	//			}
			}

	public:
		class QuestData final
		{
		public:
			unsigned char getQuestIndex() const;

	unsigned char QuestDialogControl::QuestRequirement::QuestItem::QuestData::getQuestIndex() const
	init;
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public string Title
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public string NpcName
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public string Description
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public string StateText
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public LegacyQuestState State
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public List<QuestRequirement> Requirements
	//			{
	//				get;
	//				init;
	//			} = new();
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public List<QuestItem> RequiredItems
	//			{
	//				get;
	//				init;
	//			} = new();
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public bool CanProceed
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public string BlockReason
	//			{
	//				get;
	//				init;
	//			}
		}

			// ═══════════════════════════════════════════════════════════════
			// FIELDS
			// ═══════════════════════════════════════════════════════════════


QuestDialogControl *QuestDialogControl::QuestRequirement::QuestItem::QuestData::_instance;
		private:
			static QuestDialogControl *_instance;
ILogger *const QuestDialogControl::QuestRequirement::QuestItem::QuestData::_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<QuestDialogControl*>();
			static ILogger *const _logger;

			RenderTarget2D *_staticSurface;
			bool _staticSurfaceDirty = true;
			SpriteFont *_font;

			Rectangle *_headerRect;
			Rectangle *_contentRect;
			Rectangle *_requirementsRect;
			Rectangle *_itemsRect;
			Rectangle *_footerRect;
			Rectangle *_acceptButtonRect;
			Rectangle *_rejectButtonRect;

			bool _acceptHovered = false;
			bool _rejectHovered = false;
			bool _acceptPressed = false;
			bool _rejectPressed = false;
			bool _mouseCaptured = false;
			bool _isDragging = false;
			Point *_dragOffset;
			DateTime _lastClickTime = DateTime::MinValue;

			QuestData *_questData;
			int _calculatedHeight = 0;
			bool _infoOnly = false;

		public:
			TangibleEvent<System.Action> *Accepted = new TangibleEvent<System.Action>();
			TangibleEvent<System.Action> *Rejected = new TangibleEvent<System.Action>();
			TangibleEvent<System.Action> *DialogClosed = new TangibleEvent<System.Action>();

			// ═══════════════════════════════════════════════════════════════
			// CONSTRUCTOR
			// ═══════════════════════════════════════════════════════════════

		private:
			private *QuestDialogControl();

	private *QuestDialogControl::QuestRequirement::QuestItem::QuestData::QuestDialogControl()
	{
	Interactive = true;
	Visible = false;
	Align = ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter;
	AutoViewSize = false;

	_calculatedHeight = MIN_WINDOW_HEIGHT;
	ControlSize = new Point(WINDOW_WIDTH, _calculatedHeight);
	ViewSize = ControlSize;

	BuildLayoutMetrics();
	}

	bool QuestDialogControl::QuestRequirement::QuestItem::QuestData::getNonDisposable() const
	{
		return true;
	}

	QuestDialogControl *QuestDialogControl::QuestRequirement::QuestItem::QuestData::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new QuestDialogControl();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
