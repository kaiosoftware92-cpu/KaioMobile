#include "OptionLabelButton.h"

using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;

bool OptionLabelButton::getChecked() const
{
	return Checked;
}

void OptionLabelButton::setChecked(bool value)
{
	Checked = value;
}

SpriteControl *OptionLabelButton::getIcon() const
{
	return Icon;
}

OptionLabelButton::OptionLabelButton()
{
	Interactive = true;
	TileWidth = 180;
	TileHeight = 29;
	ViewSize = new Point(TileWidth, TileHeight); // Ensure ViewSize is set from tile dimensions
	TileY = 0;
	BlendState = Blendings::Alpha;
	TexturePath = L"Interface/newui_btn_empty_big.tga";
	Icon = new SpriteControl();
	getIcon()->X = 7;
	getIcon()->Y = 7;
	getIcon()->Interactive = false;
	getIcon()->TileWidth = 15;
	getIcon()->TileHeight = 15;
	getIcon()->ViewSize = new Point(15, 15);
	getIcon()->TileY = 0;
	getIcon()->BlendState = Blendings::Alpha;
	getIcon()->TexturePath = L"Interface/MacroUI/MacroUI_OptionButton.tga";
}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
Task *OptionLabelButton::Initialize()
{
	if (getIcon() != nullptr)
	{
		Controls->Add(getIcon());
	}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
	await LabelButton::Initialize();
}

OptionLabelButton::~OptionLabelButton()
{
	getIcon() == nullptr ? nullptr : getIcon()->Dispose();
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//	base.Dispose();
}

void OptionLabelButton::Update(GameTime *gameTime)
{
	LabelButton::Update(gameTime);
	if (getIcon() != nullptr)
	{
		if (getChecked())
		{
			getIcon()->TileY = 0;
		}
		else
		{
			getIcon()->TileY = 1;
		}
	}
	if (IsMouseOver && IsMousePressed) // check IsMousePressed from GameControl for click visual
	{
		TileY = 2;
	}
	else if (IsMouseOver) // hover state
	{
		TileY = 1;
	}
	else
	{
		TileY = 0;
	}
}
