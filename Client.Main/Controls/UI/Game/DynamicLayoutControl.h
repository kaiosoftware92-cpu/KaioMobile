#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../UIControl.h"
#include "../IUiTexturePreloadable.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <functional>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class UIControl; }

using namespace Client::Main::Controls::UI;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game
{
	// Class storing layout data (MainLayout.json)
	class LayoutInfo
	{
	private:
		std::wstring Name;
		float ScreenX = 0;
		float ScreenY = 0;
		int Width = 0;
		int Height = 0;
		int Z = 0;

	public:
		std::wstring getName() const;
		void setName(const std::wstring &value);
		float getScreenX() const;
		void setScreenX(float value);
		float getScreenY() const;
		void setScreenY(float value);
		int getWidth() const;
		void setWidth(int value);
		int getHeight() const;
		void setHeight(int value);
		int getZ() const;
		void setZ(int value);
	};

	// Class storing texture rectangle data (MainRect.json)
	class TextureRectData
	{
	private:
		std::wstring Name;
		int X = 0;
		int Y = 0;
		int Width = 0;
		int Height = 0;

	public:
		std::wstring getName() const;
		void setName(const std::wstring &value);
		int getX() const;
		void setX(int value);
		int getY() const;
		void setY(int value);
		int getWidth() const;
		void setWidth(int value);
		int getHeight() const;
		void setHeight(int value);
	};

	// Extends UIControl with RenderOrder – facilitates sorting during rendering
	class ExtendedUIControl : public UIControl
	{
	private:
		int RenderOrder = 0;

	public:
		int getRenderOrder() const;
		void setRenderOrder(int value);
	};

	/// <summary>
	/// Base class for dynamic control layout.
	/// Responsible for loading data from JSON files, scaling, and setting custom alpha values.
	/// </summary>
	class DynamicLayoutControl : public ExtendedUIControl, public IUiTexturePreloadable
	{
	private:
		int DesignWidth = 1280;
		int DesignHeight = 720;
		float CustomScale = 1.0f;
		std::vector<LayoutInfo*> LayoutInfos;
		std::vector<TextureRectData*> TextureRectDatas;
		std::unordered_map<std::wstring, std::function<UIControl*(LayoutInfo*)>*> ControlFactories = std::unordered_map<std::wstring, std::function<UIControl*(LayoutInfo*)>*>();
		std::unordered_map<std::wstring, float> AlphaOverrides = std::unordered_map<std::wstring, float>();

		// Base resolution of the project
	protected:
		int getDesignWidth() const;
		void setDesignWidth(int value);
		int getDesignHeight() const;
		void setDesignHeight(int value);

		// Scaling multiplier – can be changed to increase or decrease control sizes.
	public:
		float getCustomScale() const;
		void setCustomScale(float value);

	protected:
		std::vector<LayoutInfo*> getLayoutInfos() const;
		void setLayoutInfos(const std::vector<LayoutInfo*> &value);
		std::vector<TextureRectData*> getTextureRectDatas() const;
		void setTextureRectDatas(const std::vector<TextureRectData*> &value);

		// Factory dictionary – enables creation of custom controls (e.g., MP/HP)
		std::unordered_map<std::wstring, std::function<UIControl*(LayoutInfo*)>*> getControlFactories() const;
		void setControlFactories(const std::unordered_map<std::wstring, std::function<UIControl*(LayoutInfo*)>*> &value);

		// Dictionary specifying a custom alpha value for selected elements
		std::unordered_map<std::wstring, float> getAlphaOverrides() const;
		void setAlphaOverrides(const std::unordered_map<std::wstring, float> &value);

		// Abstract properties that must be overridden by the inheriting class to provide the appropriate resources.
		virtual std::wstring getLayoutJsonResource() const = 0;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
