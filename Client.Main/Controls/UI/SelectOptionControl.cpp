#include "SelectOptionControl.h"
#include "LabelButton.h"

using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

std::optional<KeyValuePair<std::wstring, int>*> SelectOptionControl::getValue() const
{
	return optionPicker->Value;
}

void SelectOptionControl::setValue(const std::optional<KeyValuePair<std::wstring, int>*> &value)
{
	optionPicker->Value = value;
}

std::wstring SelectOptionControl::getText() const
{
	return getButton()->getLabel()->Text;
}

void SelectOptionControl::setText(const std::wstring &value)
{
	getButton()->getLabel()->Text = value;
}

std::wstring SelectOptionControl::getPlaceholder() const
{
	return placeholder;
}

void SelectOptionControl::setPlaceholder(const std::wstring &value)
{
	placeholder = value;
	getButton()->getLabel()->Text = value;
}

std::vector<KeyValuePair<std::wstring, int>*> SelectOptionControl::getOptions() const
{
	return optionPicker::Options;
}

void SelectOptionControl::setOptions(const std::vector<KeyValuePair<std::wstring, int>*> &value)
{
	optionPicker->Options = value;
}

ControlAlign SelectOptionControl::getButtonAlign() const
{
	return buttonAlign;
}

void SelectOptionControl::setButtonAlign(ControlAlign value)
{
	buttonAlign = value;
}

SpriteControl *SelectOptionControl::getIcon() const
{
	return Icon;
}

LabelButton *SelectOptionControl::getButton() const
{
	return Button;
}

OptionPickerControl *SelectOptionControl::getOptionPicker() const
{
	return optionPicker;
}

SelectOptionControl::SelectOptionControl()
{
	Interactive = true;
	Button = new LabelButton();
	LabelControl tempVar();
	getButton()->setLabel(&tempVar);
	getButton()->getLabel()->X = 8;
	getButton()->getLabel()->Align = ControlAlign::VerticalCenter;
	getButton()->Align = this->Align;
	getButton()->X = 10;

	AutoViewSize = true;
	Icon = new SpriteControl();
	getIcon()->X = 180 - 16 - 8;
	getIcon()->Y = 6;
	getIcon()->Interactive = false;
	getIcon()->TileWidth = 32;
	getIcon()->TileHeight = 32;
	getIcon()->Scale = 0.5f;
	getIcon()->ViewSize = new Point(32, 32);
	getIcon()->TileY = 0;
	getIcon()->BlendState = Blendings::Alpha;
	getIcon()->TexturePath = L"Interface/GFx/chat_btsize02.dds";
}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
Task *SelectOptionControl::Initialize()
{
	Controls->Add(getButton());
	getButton()->Align = Align;
	getButton()->Controls->Add(getIcon());
	getButton()->Click += OnButtonClick;
	Controls->Add(optionPicker);
	optionPicker->Options = getOptions();
	optionPicker::ValueChanged += OnValueChanged;
	if (getButtonAlign() == ControlAlign::Bottom)
	{
		optionPicker->Margin = Margin();
		optionPicker::Margin->Bottom = getButton()->ViewSize.Y + 10;
		getButton()->Align = ControlAlign::Bottom;
		getButton()->Margin = Margin();
		getButton()->Margin->Bottom = 10;
		Align = ControlAlign::Bottom;
	}
	else
	{
	if (getButtonAlign() == ControlAlign::Top)
	{
		optionPicker->Margin = Margin();
		optionPicker::Margin->Top = getButton()->ViewSize.Y;
	}
	}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
	await UIControl::Initialize();
}

SelectOptionControl::~SelectOptionControl()
{
	getButton()->Click -= OnButtonClick;
	optionPicker::ValueChanged -= OnValueChanged;
	delete getIcon();
	delete optionPicker;
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//	base.Dispose();
}

bool SelectOptionControl::ProcessMouseScroll(int scrollDelta)
{
	return optionPicker::ProcessMouseScroll(scrollDelta);
}

void SelectOptionControl::OnButtonClick(std::any sender, EventArgs *e)
{
	optionPicker->Visible = !optionPicker->Visible;
	OptionPickerVisibleChanged +== nullptr ? nullptr : OptionPickerVisibleChanged::Invoke(this, optionPicker->Visible);
}

void SelectOptionControl::OnValueChanged(std::any sender, std::optional<KeyValuePair<std::wstring, int>*> &e)
{
	if (!e)
	{
		setText(L"");
		return;
	}
	setText(e.value()->first);
	ValueChanged +== nullptr ? nullptr : ValueChanged::Invoke(this, *e.value());
}

void SelectOptionControl::ClearValue()
{
	std::wstring tempVar = getPlaceholder();
	setText((tempVar != nullptr) ? tempVar : L"");
	setValue(std::nullopt);
}

void SelectOptionControl::HideOptionPicker()
{
	optionPicker->Visible = false;
	OptionPickerVisibleChanged +== nullptr ? nullptr : OptionPickerVisibleChanged::Invoke(this, false);
}
