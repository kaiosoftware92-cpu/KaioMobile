#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../../IUiTexturePreloadable.h"
#include "../../UIControl.h"
#include <string>
#include <vector>
#include <functional>
#include <optional>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::Game::Character { class CharacterInfoSnapshot; }

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Networking;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets;
using namespace Client::Main::Helpers;

namespace Client::Main::Controls::UI::Game::Character
{
	class CharacterInfoWindowControl : public UIControl, public IUiTexturePreloadable
	{
	private:
		static constexpr int WINDOW_WIDTH = 280;
		static constexpr int WINDOW_HEIGHT = 520;
		static constexpr int STAT_BOX_WIDTH = 170;
		static constexpr int STAT_BOX_HEIGHT = 21;
		static constexpr int BTN_STAT_COUNT = 5;

		static const std::vector<float> s_statRowY;

		static const std::vector<std::wstring> s_statShortNames;

		static const std::vector<std::wstring> s_tableTexturePaths;

		static const std::vector<std::wstring> s_additionalPreloadTextures;

	private:
		enum class TextAlignment
		{
			Left,
			Center,
			Right
		};

	private:
		class CharacterInfoTextEntry final
		{
		private:
			Vector2 *BasePosition;
			std::wstring Text = std::wstring::Empty;
			Color *Color;
			float FontScale = 0;
			TextAlignment Alignment = static_cast<TextAlignment>(0);
			bool Visible = true;

		public:
			CharacterInfoTextEntry(Vector2 *basePosition, float fontScale, Color *color, TextAlignment alignment);

			Vector2 *getBasePosition() const;
			void setBasePosition(Vector2 *value);
			std::wstring getText() const;
			void setText(const std::wstring &value);
			Color *getColor() const;
			void setColor(Color *value);
			float getFontScale() const;
			void setFontScale(float value);
			TextAlignment getAlignment() const;
			void setAlignment(TextAlignment value);
			bool getVisible() const;
			void setVisible(bool value);
		};

	private:
		class CharacterInfoButton final
		{
		private:
			Rectangle *BaseBounds;
			Texture2D *Texture;
			std::optional<Rectangle*> NormalRect;
			std::optional<Rectangle*> HoverRect;
			std::optional<Rectangle*> PressedRect;
			Point *FrameSize;
			std::function<void()> OnClick;
			bool Visible = true;
			bool Enabled = true;

		public:
			CharacterInfoButton(Rectangle *baseBounds, Texture2D *texture, std::optional<Rectangle*> &normalRect, std::optional<Rectangle*> &hoverRect, std::optional<Rectangle*> &pressedRect, std::function<void()> onClick);

			Rectangle *getBaseBounds() const;
			void setBaseBounds(Rectangle *value);
			Texture2D *getTexture() const;
			std::optional<Rectangle*> getNormalRect() const;
			std::optional<Rectangle*> getHoverRect() const;
			std::optional<Rectangle*> getPressedRect() const;
			Point *getFrameSize() const;
			std::function<void()> getOnClick() const;
			bool getVisible() const;
			void setVisible(bool value);
			bool getEnabled() const;
			void setEnabled(bool value);
		};

	private:
		Texture2D *_backgroundTexture;
		Texture2D *_topFrameTexture;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
