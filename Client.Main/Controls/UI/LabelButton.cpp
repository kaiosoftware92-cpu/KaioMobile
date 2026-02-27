//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "LabelButton.h"

using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

LabelControl *LabelButton::getLabel() const
{
	return Label;
}

void LabelButton::setLabel(LabelControl *value)
{
	Label = value;
}

LabelButton::LabelButton()
{
	Interactive = true;
	TileWidth = 180;
	TileHeight = 29;
	ViewSize = new Point(TileWidth, TileHeight); // Ensure ViewSize is set from tile dimensions
	TileY = 0;
	BlendState = Blendings::Alpha;
	TexturePath = L"Interface/newui_btn_empty_big.tga";
}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
Task *LabelButton::Initialize()
{
	if (getLabel() != nullptr)
	{
		Controls->Add(getLabel());
	}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
	await SpriteControl::Initialize();
}

LabelButton::~LabelButton()
{
	getLabel() == nullptr ? nullptr : getLabel()->Dispose();
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//	base.Dispose();
}

void LabelButton::Update(GameTime *gameTime)
{
	SpriteControl::Update(gameTime);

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

LabelButtonWide::LabelButtonWide()
{
	Interactive = true;
	TileWidth = 180;
	TileHeight = 29;
	ViewSize = new Point(TileWidth, TileHeight); // Ensure ViewSize is set from tile dimensions
	TileY = 0;
	BlendState = Blendings::Alpha;
	TexturePath = L"Interface/newui_btn_empty_big.tga";
}

LabelButtonMedium::LabelButtonMedium()
{
	Interactive = true;
	TileWidth = 108;
	TileHeight = 29;
	ViewSize = new Point(TileWidth, TileHeight); // Ensure ViewSize is set from tile dimensions
	TileY = 0;
	BlendState = Blendings::Alpha;
	TexturePath = L"Interface/newui_btn_empty.tga";
}

LabelButtonSmall::LabelButtonSmall()
{
	Interactive = true;
	TileWidth = 64;
	TileHeight = 29;
	ViewSize = new Point(TileWidth, TileHeight); // Ensure ViewSize is set from tile dimensions
	TileY = 0;
	BlendState = Blendings::Alpha;
	TexturePath = L"Interface/newui_btn_empty_small.tga";
}

LabelButtonVerySmall::LabelButtonVerySmall()
{
	Interactive = true;
	TileWidth = 54;
	TileHeight = 23;
	ViewSize = new Point(TileWidth, TileHeight); // Ensure ViewSize is set from tile dimensions
	TileY = 0;
	BlendState = Blendings::Alpha;
	TexturePath = L"Interface/newui_btn_empty_very_small.tga";
}

LabelButtonGate::LabelButtonGate()
{
	Interactive = true;
	TileWidth = 46;
	TileHeight = 36;
	ViewSize = new Point(TileWidth, TileHeight); // Ensure ViewSize is set from tile dimensions
	TileY = 0;
	BlendState = Blendings::Alpha;
	TexturePath = L"Interface/newui_Btn_gate.tga";
}

SpriteControl *IconButtonGate::getIcon() const
{
	return Icon;
}

void IconButtonGate::setIcon(SpriteControl *value)
{
	Icon = value;
}

IconButtonGate::IconButtonGate()
{
	Interactive = true;
	TileWidth = 46;
	TileHeight = 36;
	ViewSize = new Point(TileWidth, TileHeight); // Ensure ViewSize is set from tile dimensions
	TileY = 0;
	BlendState = Blendings::Alpha;
	TexturePath = L"Interface/newui_Btn_gate.tga";
}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
Task *IconButtonGate::Initialize()
{
	if (getIcon() != nullptr)
	{
		Controls->Add(getIcon());
	}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
	await SpriteControl::Initialize();
}

IconButtonGate::~IconButtonGate()
{
	getIcon() == nullptr ? nullptr : getIcon()->Dispose();
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//	base.Dispose();
}

void IconButtonGate::Update(GameTime *gameTime)
{
	SpriteControl::Update(gameTime);

	if (IsMouseOver && IsMousePressed)
	{
		TileY = 2;
		getIcon()->TileY = 1;
	} // check IsMousePressed from GameControl for click visual
	else if (IsMouseOver) // hover state
	{
		TileY = 1;
		getIcon()->TileY = 0;
	}
	else
	{
		TileY = 0;
		getIcon()->TileY = 0;
	}

}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
