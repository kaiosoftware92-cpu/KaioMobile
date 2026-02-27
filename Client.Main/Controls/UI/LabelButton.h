#pragma once

using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

private:
namespace *Client;

class LabelButton : public SpriteControl
{
private:
	LabelControl *Label;

public:
	LabelControl *getLabel() const;
	void setLabel(LabelControl *value);
	LabelButton();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
	Task *Initialize() override;

	virtual ~LabelButton();

	void Update(GameTime *gameTime) override;
};

class LabelButtonWide : public LabelButton
{
public:
	LabelButtonWide();
};


class LabelButtonMedium : public LabelButton
{
public:
	LabelButtonMedium();
};


class LabelButtonSmall : public LabelButton
{
public:
	LabelButtonSmall();
};


class LabelButtonVerySmall : public LabelButton
{
public:
	LabelButtonVerySmall();
};


class LabelButtonGate : public LabelButton
{
public:
	LabelButtonGate();
};

class IconButtonGate : public SpriteControl
{
private:
	SpriteControl *Icon;

public:
	SpriteControl *getIcon() const;
	void setIcon(SpriteControl *value);
	IconButtonGate();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
	Task *Initialize() override;

	virtual ~IconButtonGate();

	void Update(GameTime *gameTime) override;
};


class LabelButtonRound : public LabelButton
{
public:
	LabelButtonRound();
};


