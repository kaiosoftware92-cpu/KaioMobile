//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DynamicLayoutControl.h"
#include "../TextureControl.h"

using namespace Client::Main::Controls::UI;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game
{

	std::wstring LayoutInfo::getName() const
	{
		return Name;
	}

	void LayoutInfo::setName(const std::wstring &value)
	{
		Name = value;
	}

	float LayoutInfo::getScreenX() const
	{
		return ScreenX;
	}

	void LayoutInfo::setScreenX(float value)
	{
		ScreenX = value;
	}

	float LayoutInfo::getScreenY() const
	{
		return ScreenY;
	}

	void LayoutInfo::setScreenY(float value)
	{
		ScreenY = value;
	}

	int LayoutInfo::getWidth() const
	{
		return Width;
	}

	void LayoutInfo::setWidth(int value)
	{
		Width = value;
	}

	int LayoutInfo::getHeight() const
	{
		return Height;
	}

	void LayoutInfo::setHeight(int value)
	{
		Height = value;
	}

	int LayoutInfo::getZ() const
	{
		return Z;
	}

	void LayoutInfo::setZ(int value)
	{
		Z = value;
	}

	std::wstring TextureRectData::getName() const
	{
		return Name;
	}

	void TextureRectData::setName(const std::wstring &value)
	{
		Name = value;
	}

	int TextureRectData::getX() const
	{
		return X;
	}

	void TextureRectData::setX(int value)
	{
		X = value;
	}

	int TextureRectData::getY() const
	{
		return Y;
	}

	void TextureRectData::setY(int value)
	{
		Y = value;
	}

	int TextureRectData::getWidth() const
	{
		return Width;
	}

	void TextureRectData::setWidth(int value)
	{
		Width = value;
	}

	int TextureRectData::getHeight() const
	{
		return Height;
	}

	void TextureRectData::setHeight(int value)
	{
		Height = value;
	}

	int ExtendedUIControl::getRenderOrder() const
	{
		return RenderOrder;
	}

	void ExtendedUIControl::setRenderOrder(int value)
	{
		RenderOrder = value;
	}

	int DynamicLayoutControl::getDesignWidth() const
	{
		return DesignWidth;
	}

	void DynamicLayoutControl::setDesignWidth(int value)
	{
		DesignWidth = value;
	}

	int DynamicLayoutControl::getDesignHeight() const
	{
		return DesignHeight;
	}

	void DynamicLayoutControl::setDesignHeight(int value)
	{
		DesignHeight = value;
	}

	float DynamicLayoutControl::getCustomScale() const
	{
		return CustomScale;
	}

	void DynamicLayoutControl::setCustomScale(float value)
	{
		CustomScale = value;
	}

	std::vector<LayoutInfo*> DynamicLayoutControl::getLayoutInfos() const
	{
		return LayoutInfos;
	}

	void DynamicLayoutControl::setLayoutInfos(const std::vector<LayoutInfo*> &value)
	{
		LayoutInfos = value;
	}

	std::vector<TextureRectData*> DynamicLayoutControl::getTextureRectDatas() const
	{
		return TextureRectDatas;
	}

	void DynamicLayoutControl::setTextureRectDatas(const std::vector<TextureRectData*> &value)
	{
		TextureRectDatas = value;
	}

	std::unordered_map<std::wstring, std::function<UIControl*(LayoutInfo*)>*> DynamicLayoutControl::getControlFactories() const
	{
		return ControlFactories;
	}

	void DynamicLayoutControl::setControlFactories(const std::unordered_map<std::wstring, std::function<UIControl*(LayoutInfo*)>*> &value)
	{
		ControlFactories = value;
	}

	std::unordered_map<std::wstring, float> DynamicLayoutControl::getAlphaOverrides() const
	{
		return AlphaOverrides;
	}

	void DynamicLayoutControl::setAlphaOverrides(const std::unordered_map<std::wstring, float> &value)
	{
		AlphaOverrides = value;
	}

	std::wstring DynamicLayoutControl::getDefaultTexturePath() const
	{
		return L"Interface/GFx/main_IE.ozd";
	}

	DynamicLayoutControl::DynamicLayoutControl()
	{
		LoadLayoutData();
		CreateControls();
		UpdateLayout();
	}

	std::vector<std::wstring> DynamicLayoutControl::EnumeratePreloadTextures()
	{
		if (!StringHelper::isEmptyOrWhiteSpace(getDefaultTexturePath()))
		{
//C# TO C++ CONVERTER TODO TASK: C++ does not have an equivalent to the C# 'yield' keyword:
			yield return getDefaultTexturePath();
		}
	}

	std::vector<std::wstring> DynamicLayoutControl::GetPreloadTexturePaths()
	{
		std::vector<std::wstring> tempVar = EnumeratePreloadTextures();
		return tempVar ? tempVar : Array::Empty<std::wstring>();
	}

	void DynamicLayoutControl::LoadLayoutData()
	{
		setLayoutInfos(LoadEmbeddedJson<std::vector<LayoutInfo*>>(getLayoutJsonResource()));
		setTextureRectDatas(LoadEmbeddedJson<std::vector<TextureRectData*>>(getTextureRectJsonResource()));

		// Sort by Z (from lowest to highest)
		setLayoutInfos(getLayoutInfos().OrderBy([&] (std::any info)
		{
			info::Z;
		})->ToList());
	}

	void DynamicLayoutControl::CreateControls()
	{
		for (auto info : getLayoutInfos())
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
