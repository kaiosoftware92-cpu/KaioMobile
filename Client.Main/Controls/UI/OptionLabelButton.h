#pragma once

#include "LabelButton.h"

using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;

private:
namespace *Client;

class OptionLabelButton : public LabelButton
{
private:
	bool Checked = false;
	SpriteControl *Icon;

public:
	bool getChecked() const;
	void setChecked(bool value);
	SpriteControl *getIcon() const;
	OptionLabelButton();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
	Task *Initialize() override;

	virtual ~OptionLabelButton();

	void Update(GameTime *gameTime) override;
};
