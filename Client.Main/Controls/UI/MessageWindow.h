#pragma once

#include "DialogControl.h"
#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class TextureControl; }
namespace Client::Main::Controls::UI { class LabelControl; }
namespace Client::Main::Controls::UI { class OkButton; }

using namespace Client::Main::Models;
using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Controls::UI
{
	class MessageWindow : public DialogControl
	{
	private:
		TextureControl *const _background;
		LabelControl *const _label;
		OkButton *const _okButton;
		static ILogger *const _logger;

	public:
		virtual ~MessageWindow()
		{
			delete _background;
			delete _label;
			delete _okButton;
		}

		std::wstring getText() const;
		void setText(const std::wstring &value);

	private:
		MessageWindow();

		void AdjustSizeAndLayout();

	public:
		static MessageWindow *Show(const std::wstring &text);

		void Draw(GameTime *gameTime) override;
	};
}
