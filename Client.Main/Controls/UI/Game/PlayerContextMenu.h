#pragma once

#include "../UIControl.h"
#include <string>
#include <cmath>
#include <any>
#include "stringhelper.h"
#include "tangible_event.h"

using namespace Client::Main;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game
{
	/// <summary>
	/// Context menu for remote player interactions (Party, Trade).
	/// Triggered by ALT + Right Click on a remote player.
	/// </summary>
	class PlayerContextMenu : public UIControl
	{
	private:
		static ILogger *const _logger;

		ButtonControl *const _partyButton;
		ButtonControl *const _tradeButton;
		ButtonControl *const _duelButton;
		ButtonControl *const _storeButton;
		ButtonControl *const _whisperButton;

		unsigned short _targetPlayerId = 0;
		std::wstring _targetPlayerName;

	public:
		TangibleEvent<System.Action<string>> *WhisperRequested = new TangibleEvent<System.Action<string>>();
		TangibleEvent<System.Action<ushort, string>> *DuelRequested = new TangibleEvent<System.Action<ushort, string>>();

		virtual ~PlayerContextMenu()
		{
			delete _partyButton;
			delete _tradeButton;
			delete _duelButton;
			delete _storeButton;
			delete _whisperButton;
		}

		PlayerContextMenu();

		/// <summary>
		/// Sets the target player for context menu actions.
		/// </summary>
		void SetTarget(unsigned short playerId, const std::wstring &playerName);

		unsigned short getTargetPlayerId() const;
		std::wstring getTargetPlayerName() const;

		void SetDuelButtonEnabled(bool enabled);

		/// <summary>
		/// Shows the context menu at the specified screen position.
		/// Position is clamped to stay within screen bounds.
		/// </summary>
		void ShowAt(int x, int y);

		/// <summary>
		/// Handles Party Invite button click.
		/// </summary>
	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async void OnPartyInviteClicked(Object sender, EventArgs e)
		void OnPartyInviteClicked(std::any sender, EventArgs *e);

		/// <summary>
		/// Handles Trade Request button click.
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async void OnTradeRequestClicked(Object sender, EventArgs e)
		void OnTradeRequestClicked(std::any sender, EventArgs *e);

		void OnDuelRequestClicked(std::any sender, EventArgs *e);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async void OnStoreRequestClicked(Object sender, EventArgs e)
		void OnStoreRequestClicked(std::any sender, EventArgs *e);

		void OnWhisperClicked(std::any sender, EventArgs *e);

		/// <summary>
		/// Override to consume clicks inside menu (prevent click-through).
		/// </summary>
	public:
		bool OnClick() override;

//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		private (ButtonControl party, ButtonControl trade, ButtonControl duel, ButtonControl store, ButtonControl whisper) CreateButtons()
//		{
//			int x = 5;
//			int y = 5;
//			int width = 160;
//			int height = 28;
//
//			ButtonControl Make(string text, int offsetY)
//			{
//				return new ButtonControl { Text = text, X = x, Y = offsetY, ControlSize = new Point(width, height), ViewSize = new Point(width, height), AutoViewSize = false, BackgroundColor = new Color(50, 50, 80, 200), HoverBackgroundColor = new Color(80, 80, 120, 220), PressedBackgroundColor = new Color(40, 40, 70, 220), FontSize = 12f, TextColor = Color.White };
//			}
//
//			var party = Make("Party Invite", y);
//			var trade = Make("Trade Request", y + height * 1);
//			var duel = Make("Duel Request", y + height * 2);
//			var store = Make("View Store", y + height * 3);
//			var whisper = Make("Whisper", y + height * 4);
//
//			return (party, trade, duel, store, whisper);
//		}
	};
}
