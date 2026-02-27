#pragma once

#include "../../UIControl.h"
#include <string>
#include <vector>
#include <cmath>
#include <any>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Party
{
	class PartyMemberControl : public UIControl
	{
	private:
		PartyMemberInfo *MemberInfo;
		bool IsCurrentPlayer = false;

		LabelControl *const _nameLabel;
		LabelControl *const _infoLabel;

		LabelControl *const _healthPercentLabel;
		ButtonControl *const _leaveButton;

		const std::vector<ColorBarControl*> _healthSegments;

	public:
		virtual ~PartyMemberControl()
		{
			delete _nameLabel;
			delete _infoLabel;
			delete _healthPercentLabel;
			delete _leaveButton;
		}

		PartyMemberInfo *getMemberInfo() const;
		void setMemberInfo(PartyMemberInfo *value);
		bool getIsCurrentPlayer() const;
		void setIsCurrentPlayer(bool value);

		PartyMemberControl();

	private:
		Color *GetHealthSegmentColor(int segmentIndex);

	public:
		void UpdateData(PartyMemberInfo *memberInfo, bool isCurrentPlayer = false);

	private:
		void UpdateHealthSegments(float healthPercentage);

		void OnLeaveButtonClick(std::any sender, System::EventArgs *e);
	};
}
