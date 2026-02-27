//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "OptionPickerControl.h"
#include "../../Models/ControlAlign.h"

using namespace Client::Main::Controls::UI::Common;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

KeyValuePair<std::wstring, int> OptionControl::getOption() const
{
	return Option;
}

void OptionControl::setOption(KeyValuePair<std::wstring, int> value)
{
	Option = *value;
}

bool OptionControl::OnClick()
{
	Click +== nullptr ? nullptr : Click::Invoke(this, *getOption());
	return Click != nullptr;
}

int OptionPickerControl::getItemsVisible() const
{
	return itemsVisible;
}

void OptionPickerControl::setItemsVisible(int value)
{
	if (itemsVisible == value)
	{
		return;
	}
	itemsVisible = value;
	RefreshScrollableUI();
}

unsigned short OptionPickerControl::getListItemWidth() const
{
	return listItemWidth;
}

void OptionPickerControl::setListItemWidth(unsigned short value)
{
	if (listItemWidth == value)
	{
		return;
	}
	listItemWidth = value;
	RefreshList();
	RefreshScrollableUI();
}

int OptionPickerControl::getCurrentScrollOffset() const
{
	return _currentScrollOffset;
}

void OptionPickerControl::setCurrentScrollOffset(int value)
{
	_currentScrollOffset = value;
}

std::vector<KeyValuePair<std::wstring, int>*> OptionPickerControl::getOptions() const
{
	return options;
}

void OptionPickerControl::setOptions(const std::vector<KeyValuePair<std::wstring, int>*> &value)
{
	options = value;
	if (!isInitialized)
	{
		return;
	}
	RefreshList();
	UpdateScrollbarState();
}

std::optional<KeyValuePair<std::wstring, int>*> OptionPickerControl::getValue() const
{
	return _value;
}

void OptionPickerControl::setValue(const std::optional<KeyValuePair<std::wstring, int>*> &value)
{
	if (_value && value && !_value ? nullptr : _value.Key == !value ? nullptr : value.Key && !_value ? nullptr : _value.value() == !value ? nullptr : value.value())
	{
		return;
	}
	_value = value;
	RefreshOptionSelectedState();
}

OptionPickerControl::OptionPickerControl()
{
	setAutoViewSize(false);
	setInteractive(true);
	Point tempVar(LIST_PADDING_LEFT + getListItemWidth() + LIST_PADDING_RIGHT + SCROLLBAR_WIDTH, LIST_PADDING_TOP + LIST_PADDING_BOTTOM + LIST_ITEM_HEIGHT * getItemsVisible() + LIST_GAP * getItemsVisible() - LIST_GAP);
	setViewSize(&tempVar);
	_scrollBar = new ScrollBarControl(32);
	_scrollBar->setX(LIST_PADDING_LEFT + getListItemWidth());
	_scrollBar->setY(LIST_PADDING_TOP);
	_scrollBar->setHeight(LIST_ITEM_HEIGHT * getItemsVisible() + LIST_GAP * getItemsVisible() - LIST_GAP);
	_scrollBar->setWidth(SCROLLBAR_WIDTH);
	_scrollBar->setVisible(false);
	_scrollBar->setThumbHeightAdjustmentFactor(0.2f);
	_scrollBar->ValueChanged->addListener([&] (s, e)
	{
		OnScrollChanged();
	});
	getControls()->Add(_scrollBar);
	// BackgroundColor = Color.Black;
}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
Task *OptionPickerControl::Initialize()
{

	RefreshList();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
	await UIControl::Initialize();
	isInitialized = true;
}

void OptionPickerControl::OnScrollChanged()
{
	if (_currentScrollOffset != _scrollBar->getValue())
	{
		_currentScrollOffset = _scrollBar->getValue();
		RefreshOptionsVisibility();
	}
}

void OptionPickerControl::OnOptionClick(std::any sender, KeyValuePair<std::wstring, int> *e)
{
	setValue(*e);
	ValueChanged +== nullptr ? nullptr : ValueChanged::Invoke(this, getValue());
}

bool OptionPickerControl::ProcessMouseScroll(int scrollDelta)
{
	if (!getVisible() || !getIsMouseOver()) // only process if visible and mouse is over this control
	{
		return false;
	}
	int scrollDirection = scrollDelta > 0 ? 1 : -1;

	if (_scrollBar != nullptr && _scrollBar->getVisible() && _scrollBar->getIsMouseOver())
	{
		// if the scrollbar handles it, then the OptionPickerDialog also considers it handled.
		if (_scrollBar->ProcessMouseScroll(scrollDirection))
		{
			return true;
		}
	}
	// scrollbar didn't handle (or wasn't applicable), the OptionPickerDialog itself doesn't have other scrollable content here.
	// However, if it had its own direct scrollable list without a scrollbar, logic would go here.
	// For now, if mouse is over the window but not its scrollbar, and scroll happens,
	// we could argue it's still "consuming" it for this window context even if no direct action.
	// But return false if no action taken by the window itself.
	// For simplicity and to prevent pass-through if the window is clearly the focus:
	if (_scrollBar != nullptr && _scrollBar->getVisible()) // a scrollbar exists, assume scroll should be for it
	{
		_scrollBar->setValue(_scrollBar->getValue() - scrollDirection); // scrollDelta: positive for up, negative for down
		return true;
	}

	return false; // window didn't use the scroll (e.g., no scrollbar visible)
}

void OptionPickerControl::UpdateScrollbarState()
{
	bool needsScrollbar = getOptions().size() > getItemsVisible();

	if (_scrollBar->getVisible() != needsScrollbar)
	{
		_scrollBar->setVisible(needsScrollbar);
		RefreshList();
	}

	if (needsScrollbar)
	{
		_scrollBar->setMin(0);
		_scrollBar->setMax(std::max(0, getOptions().size() - getItemsVisible()));
		_scrollBar->setValue(_currentScrollOffset);
		_scrollBar->SetListMetrics(getItemsVisible(), getOptions().size());
	}
}

void OptionPickerControl::RefreshList()
{
	auto optionControls = getControls()->OfType<OptionControl*>().ToList(); // copy to avoid modifying during iteration
	for (auto optionControl : optionControls)
	{
		getControls()->Remove(optionControl);
		optionControl.Click -= OnOptionClick;
		delete optionControl;
	}
	CachedOptionControls = [];

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
