#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <vector>
#include <stdexcept>
#include <any>
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls { class WorldControl; }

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
	class GameControl : public IChildItem<GameControl*>, public IDisposable
	{
	private:
		GameControl *Parent;
		ChildrenCollection<GameControl*> *Controls;
		GameControlStatus Status = GameControlStatus::NonInitialized;
		ControlAlign Align = static_cast<ControlAlign>(0);
		bool AutoViewSize = true;
		bool Interactive = false;
		int X = 0;
		int Y = 0;
		float Scale = 1.0f;
		Margin Margin = getMargin().Empty;
		Margin Padding = Margin();
		Color *BorderColor;
		int BorderThickness = 0;
		Color *BackgroundColor = Color::Transparent;
		Point *Offset;
		bool Visible = true;
		std::any Tag;
		std::wstring Name;
		float Alpha = 1.0f;
		bool IsMouseOver = false;
		bool IsMousePressed = false;

	public:
		virtual bool getNonDisposable() const;

		// Fields
	private:
		Point *_controlSize, *_viewSize;
		bool _isCurrentlyPressedByMouse = false;
		static ILogger *const _logger;

		// Properties
	public:
		GraphicsDevice *getGraphicsDevice() const;
		GameControl *getRoot() const;
		GameControl *getParent() const override;
		void setParent(GameControl *value) override;
		BaseScene *getScene() const;
		virtual WorldControl *getWorld() const;

		ChildrenCollection<GameControl*> *getControls() const;
		void setControls(ChildrenCollection<GameControl*> *value);
		GameControlStatus getStatus() const;
		void setStatus(GameControlStatus value);
		ControlAlign getAlign() const;
		void setAlign(ControlAlign value);
		bool getAutoViewSize() const;
		void setAutoViewSize(bool value);
		bool getInteractive() const;
		void setInteractive(bool value);
		int getX() const;
		void setX(int value);
		int getY() const;
		void setY(int value);
		Point *getControlSize() const;
		void setControlSize(Point *value);
		Point *getViewSize() const;
		void setViewSize(Point *value);
		float getScale() const;
		void setScale(float value);
		Margin getMargin() const;
		void setMargin(Margin value);
		Margin getPadding() const;
		void setPadding(Margin value);
		Color *getBorderColor() const;
		void setBorderColor(Color *value);
		int getBorderThickness() const;
		void setBorderThickness(int value);
		Color *getBackgroundColor() const;
		void setBackgroundColor(Color *value);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
