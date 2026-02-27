#pragma once

#include "../../GameControl.h"
#include <string>
#include <vector>
#include <any>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::SelectCharacter { class CharacterClassInfo; }
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Controls::UI::SelectCharacter
{
	/// <summary>
	/// Dialog for creating a new character with class selection.
	/// </summary>
	class CharacterCreationDialog : public GameControl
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
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<CharacterClassInfo> _availableClasses;
		std::vector<CharacterClassInfo> _availableClasses;
		int _selectedClassIndex = 0;

		LabelControl *_titleLabel;
		TextBoxControl *_nameInput;
		LabelControl *_classLabel;
		LabelControl *_classDescriptionLabel;
		ButtonControl *_previousClassButton;
		ButtonControl *_nextClassButton;
		ButtonControl *_createButton;
		ButtonControl *_cancelButton;

		// Static surface cache for background (following muonline-ui-design pattern)
		RenderTarget2D *_backgroundSurface;
		bool _surfaceNeedsRedraw = true;
		double _bringToFrontTimer = 0;
		static constexpr double BRING_TO_FRONT_INTERVAL = 0.1; // Throttle to every 100ms

	public:
		TangibleEvent<EventHandler<(string Name, CharacterClassNumber Class)>> *CharacterCreateRequested = new TangibleEvent<EventHandler<(string Name, CharacterClassNumber Class)>>();
		TangibleEvent<EventHandler> *CancelRequested = new TangibleEvent<EventHandler>();

	private:
		class CharacterClassInfo
		{
		public:
			CharacterClassNumber *Class;
			std::wstring Name;
			std::wstring Description;
			virtual ~CharacterClassInfo()
			{
				delete Class;
			}

		};

	public:
		CharacterCreationDialog();

	private:
		void InitializeControls();

		ButtonControl *CreateModernNavigationButton(const std::wstring &arrow);

		ButtonControl *CreateModernButton(const std::wstring &text, Color *baseColor);

		void ChangeClass(int direction);

		void UpdateClassDisplay();

		void OnCreateButtonClick(std::any sender, EventArgs *e);

	public:
		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		void DrawCachedBackground();

	public:
		virtual ~CharacterCreationDialog();

	protected:
		void OnScreenSizeChanged() override;
	};
}
