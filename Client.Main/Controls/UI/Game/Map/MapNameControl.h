#pragma once

#include "../../TextureControl.h"
#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }
namespace Client::Main::Controls::UI::Game { class LayoutInfo; }
namespace Client::Main::Controls::UI::Game { class TextureRectData; }

using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Map
{
	class MapNameControl : public TextureControl
	{
	private:
		float _displayTimer = 0.0f;
		LabelControl *_label;

	public:
		virtual ~MapNameControl()
		{
			delete _label;
		}

		MapNameControl();

		std::wstring getLabelText() const;
		void setLabelText(const std::wstring &value);

		void Update(GameTime *gameTime) override;


		void Draw(GameTime *gameTime) override;

	private:
		void UpdateLabelPosition();

		LayoutInfo *LoadLayoutInfo();

		TextureRectData *LoadTextureRectData();
	};
}
