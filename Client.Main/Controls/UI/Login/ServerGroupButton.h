#pragma once

#include "../SpriteControl.h"
#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Login
{
	class ServerGroupButton : public SpriteControl
	{
	private:
		unsigned char Index = 0;
		bool Selected = false;

		LabelControl *const _label;

	public:
		virtual ~ServerGroupButton()
		{
			delete _label;
		}

		unsigned char getIndex() const;
		void setIndex(unsigned char value);
		std::wstring getName() const;
		void setName(const std::wstring &value);
		bool getSelected() const;
		void setSelected(bool value);

		ServerGroupButton();

		void Update(GameTime *gameTime) override;
	};
}
