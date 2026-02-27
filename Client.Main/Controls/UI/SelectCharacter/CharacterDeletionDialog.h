#pragma once

#include "../../GameControl.h"
#include <string>
#include <any>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::SelectCharacter
{
	/// <summary>
	/// Dialog for confirming character deletion with security code input.
	/// </summary>
	class CharacterDeletionDialog : public GameControl
	{
		// ═══════════════════════════════════════════════════════════════
		// MODERN DARK THEME - Matching SelectCharacterScene
		// ═══════════════════════════════════════════════════════════════
	private:
		class Theme final
		{
			// Background layers
		public:
			static Color *const BgDarkest;
			static Color *const BgDark;
			static Color *const BgMid;
			static Color *const BgLight;
			static Color *const BgLighter;

			// Accent - Warm Gold
			static Color *const Accent;
			static Color *const AccentBright;
			static Color *const AccentDim;
			static Color *const AccentGlow;

			// Secondary accent - Cool Blue
			static Color *const Secondary;
			static Color *const SecondaryBright;
			static Color *const SecondaryDim;

			// Borders
			static Color *const BorderOuter;
			static Color *const BorderInner;
			static Color *const BorderHighlight;

			// Text
			static Color *const TextWhite;
			static Color *const TextGold;
			static Color *const TextGray;
			static Color *const TextDark;

			// Status colors
			static Color *const Success;
			static Color *const Warning;
			static Color *const Danger;
		};

	private:
		RenderTarget2D *_backgroundSurface;
		bool _surfaceNeedsRedraw = true;
		double _bringToFrontTimer = 0;
		static constexpr double BRING_TO_FRONT_INTERVAL = 0.1; // Throttle to every 100ms
		const std::wstring _characterName;
		LabelControl *_titleLabel;
		LabelControl *_messageLabel;
		LabelControl *_securityCodeLabel;
		TextBoxControl *_securityCodeInput;
		ButtonControl *_confirmButton;
		ButtonControl *_cancelButton;

	public:
		TangibleEvent<EventHandler<string>> *DeleteConfirmed = new TangibleEvent<EventHandler<string>>();
		TangibleEvent<EventHandler> *CancelRequested = new TangibleEvent<EventHandler>();

		CharacterDeletionDialog(const std::wstring &characterName);

	private:
		void InitializeControls();

		ButtonControl *CreateModernButton(const std::wstring &text, Color *baseColor);

		void OnConfirmClick(std::any sender, EventArgs *e);

		void OnCancelClick(std::any sender, EventArgs *e);

		void RegenerateBackgroundSurface();

	public:
		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		virtual ~CharacterDeletionDialog();

	protected:
		void OnScreenSizeChanged() override;
	};
}
