#pragma once

#include "OptionLabelButton.h"
#include <string>
#include <vector>
#include <any>
#include <optional>
#include "tangible_event.h"

using namespace Client::Main::Controls::UI::Common;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

private:
namespace *Client;

class OptionControl : public OptionLabelButton
{
private:
	KeyValuePair<std::wstring, int> Option = KeyValuePair<std::wstring, int>();

public:
	TangibleEvent<EventHandler<KeyValuePair<string, int>>> *Click = new TangibleEvent<EventHandler<KeyValuePair<string, int>>>();
	KeyValuePair<std::wstring, int> getOption() const;
	void setOption(KeyValuePair<std::wstring, int> value);
	bool OnClick() override;
};

class OptionPickerControl : public UIControl
{
	// CONSTANTS
private:
	int LIST_PADDING_TOP = 10;
	int LIST_PADDING_LEFT = 10;
	int LIST_PADDING_RIGHT = 2;
	int LIST_PADDING_BOTTOM = 10;
	int LIST_GAP = 3;
	int LIST_ITEM_HEIGHT = 29;

	int SCROLLBAR_WIDTH = 18;

	// FLAGS
	bool isInitialized = false;


	// PROPS

	int itemsVisible = 6;
public:
	virtual ~OptionPickerControl()
	{
		delete _scrollBar;
	}

	int getItemsVisible() const;
	void setItemsVisible(int value);
private:
	unsigned short listItemWidth = 180;
public:
	unsigned short getListItemWidth() const;
	void setListItemWidth(unsigned short value);
private:
	int _currentScrollOffset = 0;
public:
	int getCurrentScrollOffset() const;
	void setCurrentScrollOffset(int value);

private:
	std::vector<KeyValuePair<std::wstring, int>*> options;
public:
	std::vector<KeyValuePair<std::wstring, int>*> getOptions() const;
	void setOptions(const std::vector<KeyValuePair<std::wstring, int>*> &value);
private:
	std::vector<OptionControl*> CachedOptionControls = [];

	std::optional<KeyValuePair<std::wstring, int>*> _value;
public:
	std::optional<KeyValuePair<std::wstring, int>*> getValue() const;
	void setValue(const std::optional<KeyValuePair<std::wstring, int>*> &value);

private:
	ScrollBarControl *_scrollBar;

public:
	TangibleEvent<EventHandler<System.Nullable<KeyValuePair<string, int>>>> *ValueChanged = new TangibleEvent<EventHandler<System.Nullable<KeyValuePair<string, int>>>>();
	OptionPickerControl();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
	Task *Initialize() override;

private:
	void OnScrollChanged();
	void OnOptionClick(std::any sender, KeyValuePair<std::wstring, int> *e);

public:
	bool ProcessMouseScroll(int scrollDelta) override;


private:
	void UpdateScrollbarState();

	void RefreshList();

	void RefreshScrollableUI();

	void RefreshOptionsVisibility();
	void RefreshOptionSelectedState();
};
