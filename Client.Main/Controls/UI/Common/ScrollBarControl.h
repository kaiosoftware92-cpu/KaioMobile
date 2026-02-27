#pragma once

#include "../IUiTexturePreloadable.h"
#include "../UIControl.h"
#include <string>
#include <vector>
#include <cmath>
#include "tangible_event.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace Client::Main::Controllers; // Dla GraphicsManager
using namespace Client::Main::Helpers; // Dla SpriteBatchScope
using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI;

namespace Client::Main::Controls::UI::Common
{
	class ScrollBarControl : public UIControl, public IUiTexturePreloadable
	{
	private:
		float ThumbHeightAdjustmentFactor = 1.0f;
		int Width = 15;
		int Height = 100;

		const int MIN_THUMB_HEIGHT = 20;
	public:
		virtual ~ScrollBarControl()
		{
			delete _texScrollTop;
			delete _texScrollMiddle;
			delete _texScrollBottom;
			delete _texScrollThumb;
		}

		float getThumbHeightAdjustmentFactor() const;
		void setThumbHeightAdjustmentFactor(float value);
	private:
		static constexpr int SCROLL_BUTTON_VISUAL_WIDTH = 15; // Szerokość grafiki suwaka
		static constexpr int SCROLL_TRACK_VISUAL_WIDTH = 7; // Szerokość grafiki tła scrollbara
		static const std::vector<std::wstring> s_scrollTexturePaths;
		Texture2D *_texScrollTop;
		Texture2D *_texScrollMiddle;
		Texture2D *_texScrollBottom;
		Texture2D *_texScrollThumb;

		int _value = 0;
		int _max = 0;
		int _min = 0;
		float _thumbHeight = 0;
		float _thumbY = 0;
		bool _isDragging = false;
		float _dragStartY = 0;

	public:
		int getValue() const;
		void setValue(int value);

		int getMax() const;
		void setMax(int value);
		int getMin() const;
		void setMin(int value);
		int getWidth() const;
		void setWidth(int value);
		int getHeight() const;
		void setHeight(int value);

		TangibleEvent<EventHandler> *ValueChanged = new TangibleEvent<EventHandler>();

		ScrollBarControl();
		ScrollBarControl(int minThumbHeight);

		std::vector<std::wstring> GetPreloadTexturePaths() override;

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Draw(GameTime *gameTime) override;

	private:
		void UpdateThumbPosition();


		int _maxVisibleItemsInList = 1;
		int _itemsInListCount = 1;

	public:
		void SetListMetrics(int maxVisibleInList, int totalItemsInList);

		void Update(GameTime *gameTime) override;

		bool ProcessMouseScroll(int scrollDelta) override;
	};
}
