//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "GameControl.h"
#include "../MuGame.h"
#include "WorldControl.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Scenes;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Content;

namespace Client::Main::Controls
{

	bool GameControl::getNonDisposable() const
	{
		return false;
	}

ILogger *const GameControl::_logger = Microsoft::Extensions->Logging.LoggerFactory.Create([&] (std::any builder)
{
})->CreateLogger<GameControl*>();

	GraphicsDevice *GameControl::getGraphicsDevice() const
	{
		return MuGame::getInstance()->GraphicsDevice;
	}

	GameControl *GameControl::getRoot() const
	{
		Client.Main.Controls.GameControl tempVar = getParent().getRoot();
		return getParent() == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : this;
	}

	GameControl *GameControl::getParent() const
	{
		return Parent;
	}

	void GameControl::setParent(GameControl *value)
	{
		Parent = value;
	}

	BaseScene *GameControl::getScene() const
	{
		BaseScene *scene = dynamic_cast<BaseScene*>(this);
		return scene != nullptr ? scene : getParent() == nullptr ? nullptr : getParent()->getScene();
	}

	WorldControl *GameControl::getWorld() const
	{
		return getScene() == nullptr ? nullptr : getScene()->getWorld();
	}

	ChildrenCollection<GameControl*> *GameControl::getControls() const
	{
		return Controls;
	}

	void GameControl::setControls(ChildrenCollection<GameControl*> *value)
	{
		Controls = value;
	}

	GameControlStatus GameControl::getStatus() const
	{
		return Status;
	}

	void GameControl::setStatus(GameControlStatus value)
	{
		Status = value;
	}

	ControlAlign GameControl::getAlign() const
	{
		return Align;
	}

	void GameControl::setAlign(ControlAlign value)
	{
		Align = value;
	}

	bool GameControl::getAutoViewSize() const
	{
		return AutoViewSize;
	}

	void GameControl::setAutoViewSize(bool value)
	{
		AutoViewSize = value;
	}

	bool GameControl::getInteractive() const
	{
		return Interactive;
	}

	void GameControl::setInteractive(bool value)
	{
		Interactive = value;
	}

	int GameControl::getX() const
	{
		return X;
	}

	void GameControl::setX(int value)
	{
		X = value;
	}

	int GameControl::getY() const
	{
		return Y;
	}

	void GameControl::setY(int value)
	{
		Y = value;
	}

	Point *GameControl::getControlSize() const
	{
		return _controlSize;
	}

	void GameControl::setControlSize(Point *value)
	{
		_controlSize = value;
	}

	Point *GameControl::getViewSize() const
	{
		return _viewSize;
	}

	void GameControl::setViewSize(Point *value)
	{
		if (_viewSize != value)
		{
			_viewSize = value;
			OnScreenSizeChanged();
		}
	}

	float GameControl::getScale() const
	{
		return Scale;
	}

	void GameControl::setScale(float value)
	{
		Scale = value;
	}

	Margin GameControl::getMargin() const
	{
		return Margin;
	}

	void GameControl::setMargin(Margin value)
	{
		Margin = value;
	}

	Margin GameControl::getPadding() const
	{
		return Padding;
	}

	void GameControl::setPadding(Margin value)
	{
		Padding = value;
	}

	Color *GameControl::getBorderColor() const
	{
		return BorderColor;
	}

	void GameControl::setBorderColor(Color *value)
	{
		BorderColor = value;
	}

	int GameControl::getBorderThickness() const
	{
		return BorderThickness;
	}

	void GameControl::setBorderThickness(int value)
	{
		BorderThickness = value;
	}

	Color *GameControl::getBackgroundColor() const
	{
		return BackgroundColor;
	}

	void GameControl::setBackgroundColor(Color *value)
	{
		BackgroundColor = value;
	}

	Point *GameControl::getOffset() const
	{
		return Offset;
	}

	void GameControl::setOffset(Point *value)
	{
		Offset = value;
	}

	Point *GameControl::getDisplayPosition() const
	{
		return new((getParent() == nullptr ? nullptr : ((getParent()->getDisplayRectangle()->X) != nullptr) ? getParent()->getDisplayRectangle()->X : 0) + getX() + getMargin().Left - getMargin().Right + getOffset()->X, (getParent() == nullptr ? nullptr : ((getParent()->getDisplayRectangle()->Y) != nullptr) ? getParent()->getDisplayRectangle()->Y : 0) + getY() + getMargin().Top - getMargin().Bottom + getOffset()->Y);
	}

	Point *GameControl::getDisplaySize() const
	{
		return new(static_cast<int>(getViewSize()->X * getScale()), static_cast<int>(getViewSize()->Y * getScale()));
	}

	Rectangle *GameControl::getDisplayRectangle() const
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
