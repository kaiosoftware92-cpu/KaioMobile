#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../../UIControl.h"
#include "../../../../MuGame.h"
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <functional>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }
namespace Client::Main::Controls::UI::Game::PauseMenu { class OptionsPanelControl; }
namespace Client::Main::Controls::UI::Game::PauseMenu { class IOptionRow; }
namespace Client::Main::Controls { class GameControl; }

using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Scenes;
using namespace Client::Main::Networking;
using namespace Client::Main::Networking::Services;
using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Core::Client; // ClientConnectionState
using namespace Client::Main;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace MUnique::OpenMU::Network::Packets; // LogOutType
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::PauseMenu
{
	class PauseMenuControl : public UIControl
	{
	private:
		ILogger *const _logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<PauseMenuControl*>();
		EventHandler<std::vector<(std::wstring Name, MUnique::OpenMU::Network::Packets::CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)*>> _characterListHandler;
		EventHandler<LogOutType*> _logoutResponseHandler;
	private:
		class PanelControl final : public UIControl
		{
		};
	private:
		PanelControl *_panel;
		LabelControl *_titleLabel;
		ButtonControl *_btnCharacterSelect;
		ButtonControl *_btnServerSelect;
		ButtonControl *_btnOptions;
		ButtonControl *_btnExit;
		ButtonControl *_btnResume;
		bool _returnInProgress = false;
		bool _exitInProgress = false;
		OptionsPanelControl *_optionsPanel;

	public:
		TangibleEvent<EventHandler> *ResumeClicked = new TangibleEvent<EventHandler>();
		TangibleEvent<EventHandler> *CharacterSelectClicked = new TangibleEvent<EventHandler>();
		TangibleEvent<EventHandler> *ServerSelectClicked = new TangibleEvent<EventHandler>();
		TangibleEvent<EventHandler> *OptionsClicked = new TangibleEvent<EventHandler>();
		TangibleEvent<EventHandler> *ExitClicked = new TangibleEvent<EventHandler>();

		PauseMenuControl();

	private:
		static ButtonControl *CreateButton(const std::wstring &text, int x, int y, int width, int height);

		void ToggleOptionsPanel();

		// --- Internal handlers (network-aware) ---
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task HandleReturnToCharacterSelectAsync()
		Task *HandleReturnToCharacterSelectAsync();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task HandleReturnToServerSelectAsync()
		Task *HandleReturnToServerSelectAsync();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task HandleExitAsync()
		Task *HandleExitAsync();

		void ApplyBackgroundMusicSetting(bool enabled);

		void ApplyGraphicsSettings();

		void ApplyQualityPreset(GraphicsQualityPreset preset, std::function<void()> onComplete = nullptr);

		void SetVSync(bool enabled);

		void SetUnlimitedFps(bool enabled);

		void ApplyBackgroundMusicVolume();

		void ApplySoundEffectsVolume();

		void ApplyDebugPanelSetting();

	public:
		void Update(GameTime *time) override;

		virtual ~PauseMenuControl();

	private:
		void UnsubscribeCharacterListHandler(NetworkManager *net);

		void UnsubscribeLogoutHandler(NetworkManager *net);

	private:
		class OptionsPanelControl final : public UIControl
		{
		private:
			PauseMenuControl *const _owner;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<IOptionRow> _options = new();
			std::vector<IOptionRow*> _options = std::vector<IOptionRow*>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<GameControl> _dynamicControls = new();
			std::vector<GameControl*> _dynamicControls = std::vector<GameControl*>();
			static constexpr int ContentStartY = 175;
			static constexpr int OptionRowHeight = 26;
			ButtonControl *const _closeButton;
			const int _panelWidth;

		public:
			virtual ~OptionsPanelControl()
			{
				delete _owner;
				delete _closeButton;
			}

			OptionsPanelControl(PauseMenuControl *owner);

			using CategoryBuilder = std::function<void (int &currentY)>;

		private:
			void ClearDynamicControls();

			void BuildCategory(const std::wstring &categoryName, CategoryBuilder builder);

			void BuildAudioCategory();

			void BuildWorldCategory();

			void BuildQualityPresetCategory();

			void BuildRenderScaleCategory();

			void BuildGraphicsCategory();

			void BuildLightingCategory();

			void BuildShadowQualityCategory();

			void OnShadowSettingChanged();

			void BuildPerformanceCategory();

			void BuildDisplayCategory();

			void SetResolution(int width, int height);

			void SetFullscreen(bool enabled);

			void AddCategoryButton(const std::wstring &label, std::function<void()> onClick, int startY, int &currentX, int width, int height, int spacing, int perRow, int &index);

			void SetRenderScale(float scale);

			void RefreshOptions();

			void AddOption(const std::wstring &label, std::function<bool()> getter, std::function<void(bool)> setter, int &currentY, int rowHeight, std::function<void()> onChanged = nullptr);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
