#pragma once

#include "../../UIControl.h"
#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }

#nullable enable
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Buffs
{
	/// <summary>
	/// Single buff slot display - shows buff icon and basic info.
	/// </summary>
	class BuffSlotControl : public UIControl
	{
	private:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private ActiveBuffState? _buff;
		ActiveBuffState *_buff;
		LabelControl *const _buffIdLabel;

	public:
		static constexpr int SLOT_SIZE = 36;

		virtual ~BuffSlotControl()
		{
			delete _buff;
			delete _buffIdLabel;
		}

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public ActiveBuffState? Buff
		ActiveBuffState *getBuff() const;
		void setBuff(ActiveBuffState *value);

		BuffSlotControl();

	private:
		void UpdateDisplay();

		std::wstring GetBuffName(unsigned char effectId);
	};
}
