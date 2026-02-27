#pragma once

#include "BaseScene.h"
#include <string>
#include <stdexcept>
#include <any>
#include <functional>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class ServerConfigDialog; }

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controls::UI::Login;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Scenes
{
	/// <summary>
	/// Simple MonoGame scene to collect server host/port on Android before loading data.
	/// </summary>
	class ServerConfigScene : public BaseScene
	{
	private:
		ILogger *const _logger;
		ServerConfigDialog *const _dialog;
		Texture2D *_backgroundTexture;
		bool _submitted = false;

	public:
		ServerConfigScene();

	protected:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected override async Task LoadSceneContentWithProgress(System.Action<string, float> progressCallback)
		Task *LoadSceneContentWithProgress(std::function<void(const std::wstring&, float)> progressCallback) override;

	public:
		void Update(GameTime *gameTime) override;

	private:
		void OnSubmit(std::any sender, EventArgs *e);

	public:
		virtual ~ServerConfigScene();

		void Draw(GameTime *gameTime) override;
	};

	class ServerConfigDialog final : public PopupFieldDialog
	{
	private:
		TextFieldControl *const _hostInput;
		TextFieldControl *const _portInput;
		LabelControl *const _errorLabel;
		OkButton *const _okButton;

	public:
		virtual ~ServerConfigDialog()
		{
			delete _hostInput;
			delete _portInput;
			delete _errorLabel;
			delete _okButton;
		}

		std::wstring getHost() const;
		void setHost(const std::wstring &value);

		std::wstring getPortText() const;
		void setPortText(const std::wstring &value);

		TangibleEvent<EventHandler> *SubmitRequested = new TangibleEvent<EventHandler>();

		ServerConfigDialog();

		void SetValues(const std::wstring &host, const std::wstring &port);

		void SetError(const std::wstring &message);

		void ClearError();

		void FocusHost();

		void FocusPort();
	};
}
