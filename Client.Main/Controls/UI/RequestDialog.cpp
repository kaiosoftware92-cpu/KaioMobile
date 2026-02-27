//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "RequestDialog.h"
#include "LabelControl.h"
#include "../../Constants.h"
#include "../../MuGame.h"

using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;

namespace Client::Main::Controls::UI
{

Color *const RequestDialog::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const RequestDialog::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const RequestDialog::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const RequestDialog::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const RequestDialog::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const RequestDialog::Theme::Accent = new Color(212, 175, 85);
Color *const RequestDialog::Theme::AccentBright = new Color(255, 215, 120);
Color *const RequestDialog::Theme::AccentDim = new Color(140, 115, 55);
Color *const RequestDialog::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const RequestDialog::Theme::Secondary = new Color(90, 140, 200);
Color *const RequestDialog::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const RequestDialog::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const RequestDialog::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const RequestDialog::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const RequestDialog::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const RequestDialog::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const RequestDialog::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const RequestDialog::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const RequestDialog::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const RequestDialog::Theme::TextWhite = new Color(240, 240, 245);
Color *const RequestDialog::Theme::TextGold = new Color(255, 220, 130);
Color *const RequestDialog::Theme::TextGray = new Color(160, 165, 175);
Color *const RequestDialog::Theme::TextDark = new Color(100, 105, 115);
Color *const RequestDialog::Theme::Success = new Color(80, 200, 120);
Color *const RequestDialog::Theme::Warning = new Color(240, 180, 60);
Color *const RequestDialog::Theme::Danger = new Color(220, 80, 80);
ILogger *const RequestDialog::_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<RequestDialog*>();

	std::wstring RequestDialog::getText() const
	{
		return _rawText;
	}

	void RequestDialog::setText(const std::wstring &value)
	{
		_rawText = (value != nullptr) ? value : L"";
		UpdateWrappedText();
		AdjustSizeAndLayout();
	}

	RequestDialog::RequestDialog() : _label(new LabelControl();
		_label->setFontSize(14.0f);
		_label->setTextColor(Theme::TextWhite);
		_label->setTextAlign(HorizontalAlign::Center)), _acceptButton(MakeButton(L"Accept", Theme::BgDarkest, Color::Lerp(Theme::BgLight, Theme::AccentDim, 0.35f), Color::Lerp(Theme::BgDarkest, Theme::AccentDim, 0.55f), Theme::BorderInner, Theme::TextWhite, Theme::TextGold, Theme::TextDark)), _rejectButton(MakeButton(L"Reject", Theme::BgDarkest, Color::Lerp(Theme::BgLight, Theme::Danger, 0.25f), Color::Lerp(Theme::BgDarkest, Theme::Danger, 0.45f), Theme::BorderInner, Theme::TextWhite, Theme::TextGold, Theme::TextDark))
		{
		setInteractive(true); // consume mouse interactions over the dialog
		setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter);
		setAutoViewSize(false);
		setBorderThickness(0);
		setBackgroundColor(Color::Transparent);

		getControls()->Add(_label);

		_acceptButton->Click->addListener([&] (s, e)
		{
			Accepted +== nullptr ? nullptr : Accepted::Invoke(this, EventArgs::Empty);
			Close();
		});
		getControls()->Add(_acceptButton);

		_rejectButton->Click->addListener([&] (s, e)
		{
			Rejected +== nullptr ? nullptr : Rejected::Invoke(this, EventArgs::Empty);
			Close();
		});
		getControls()->Add(_rejectButton);

		AdjustButtonSize(_acceptButton);
		AdjustButtonSize(_rejectButton);

		UpdateWrappedText();
		AdjustSizeAndLayout();
		}

	void RequestDialog::SetButtonLabels(const std::wstring &acceptText, const std::wstring &rejectText)
	{
		bool layoutNeedsUpdate = false;
//C# TO C++ CONVERTER TODO TASK: The following .NET 'String.Equals' reference is not converted:
		if (!StringHelper::isEmptyOrWhiteSpace(acceptText) && !_acceptButton->getText().Equals(acceptText, StringComparison::Ordinal))
		{
			_acceptButton->setText(acceptText);
			AdjustButtonSize(_acceptButton);
			layoutNeedsUpdate = true;
		}

//C# TO C++ CONVERTER TODO TASK: The following .NET 'String.Equals' reference is not converted:
		if (!StringHelper::isEmptyOrWhiteSpace(rejectText) && !_rejectButton->getText().Equals(rejectText, StringComparison::Ordinal))
		{
			_rejectButton->setText(rejectText);
			AdjustButtonSize(_rejectButton);
			layoutNeedsUpdate = true;
		}

		if (layoutNeedsUpdate)
		{
			AdjustSizeAndLayout();
		}
	}

	void RequestDialog::AdjustButtonSize(ButtonControl *button)
	{
		auto font = GraphicsManager::getInstance() == nullptr ? nullptr : GraphicsManager::getInstance()->getFont();
		if (font == nullptr)
		{
			return;
		}

		float scale = button->getFontSize() / Constants::BASE_FONT_SIZE;
		std::wstring tempVar = button.getText();
		float width = font->MeasureString((tempVar != nullptr) ? tempVar : L"").X * scale;
		int paddedWidth = static_cast<int>(std::ceil(width)) + 24;
		int height = button->getViewSize()->Y;
		int finalWidth = std::max(paddedWidth, button->getViewSize()->X);
		Point tempVar2(finalWidth, height);
		button->setViewSize(&tempVar2);
		Point tempVar3(finalWidth, height);
		button->setControlSize(&tempVar3);
	}

	void RequestDialog::SetInfoMode()
	{
		_infoOnly = true;
		_acceptButton->setText(L"OK");
		AdjustButtonSize(_acceptButton);
		_rejectButton->setVisible(false);
		AdjustSizeAndLayout();
	}

	void RequestDialog::AdjustSizeAndLayout()
	{
		int width = BASE_BG_WIDTH;


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
