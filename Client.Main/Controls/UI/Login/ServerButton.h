#pragma once

#include "../SpriteControl.h"
#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }
namespace Client::Main::Controls::UI { class SpriteControl; }

using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Login
{
	class ServerButton : public SpriteControl
	{
	private:
		unsigned char Gauge = 0;
		unsigned char Index = 0;

		LabelControl *const _label;
		SpriteControl *_status;

	public:
		virtual ~ServerButton()
		{
			delete _label;
			delete _status;
		}

		unsigned char getGauge() const;
		void setGauge(unsigned char value);
		bool getAvailable() const;

		unsigned char getIndex() const;
		void setIndex(unsigned char value);
		std::wstring getName() const;
		void setName(const std::wstring &value);

		ServerButton();

		void Update(GameTime *gameTime) override;
	};
}
