#pragma once

#include "OptionPickerControl.h"
#include <string>
#include <vector>
#include <any>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class LabelButton;
class OptionPickerControl;

using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

private:
namespace *Client;

class SelectOptionControl : public UIControl
{
private:
	SpriteControl *Icon;
	LabelButton *Button;

public:
	std::optional<KeyValuePair<std::wstring, int>*> getValue() const;
	void setValue(const std::optional<KeyValuePair<std::wstring, int>*> &value);

	std::wstring getText() const;
	void setText(const std::wstring &value);

private:
	std::wstring placeholder;
public:
	std::wstring getPlaceholder() const;
	void setPlaceholder(const std::wstring &value);

//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//	public event EventHandler<KeyValuePair<string, int>> ValueChanged;

//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//	public event EventHandler<bool> OptionPickerVisibleChanged;
	std::vector<KeyValuePair<std::wstring, int>*> getOptions() const;
	void setOptions(const std::vector<KeyValuePair<std::wstring, int>*> &value);

private:
	ControlAlign buttonAlign = ControlAlign::Top;
public:
	ControlAlign getButtonAlign() const;
	void setButtonAlign(ControlAlign value);
private:
	SpriteControl *getIcon() const;
	LabelButton *getButton() const;

	readonly OptionPickerControl optionPicker = new()
	{
		Visible = false,
	}
public:
	OptionPickerControl *getOptionPicker() const;

	SelectOptionControl();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
	Task *Initialize() override;

	virtual ~SelectOptionControl();

	bool ProcessMouseScroll(int scrollDelta) override;

private:
	void OnButtonClick(std::any sender, EventArgs *e);
	void OnValueChanged(std::any sender, std::optional<KeyValuePair<std::wstring, int>*> &e);
public:
	void ClearValue();

	void HideOptionPicker();
};
