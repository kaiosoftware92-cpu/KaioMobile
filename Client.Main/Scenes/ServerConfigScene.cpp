//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ServerConfigScene.h"
#include "../MuGame.h"
#include "LoginScene.h"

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

	ServerConfigScene::ServerConfigScene() : _logger(MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<ServerConfigScene*>())
	{
		Color tempVar(12, 12, 20);
		setBackgroundColor(&tempVar);

		ServerConfigDialog tempVar2();
		getControls()->Add(_dialog = &tempVar2);
		_dialog->SubmitRequested->addListener(L"OnSubmit", [&] (std::any sender, System::EventArgs e) {OnSubmit(sender, e);});
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected override async Task LoadSceneContentWithProgress(System.Action<string, float> progressCallback)
	Task *ServerConfigScene::LoadSceneContentWithProgress(std::function<void(const std::wstring&, float)> progressCallback)
	{
		progressCallback == nullptr ? nullptr : progressCallback->Invoke(L"Preparing background...", 0.2f);

		try
		{
			_backgroundTexture = MuGame::getInstance()->Content->Load<Texture2D*>(L"Background");
		}
		catch (const std::runtime_error &ex)
		{
			_logger == nullptr ? nullptr : _logger->LogWarning(ex, L"Failed to load background texture. Using fallback color.");
		}

		progressCallback == nullptr ? nullptr : progressCallback->Invoke(L"Preparing configuration fields...", 0.5f);

		std::wstring tempVar = MuGame.getAppSettings().getConnectServerHost();
		std::wstring defaultHost = MuGame::getAppSettings() == nullptr ? L"" : (tempVar != nullptr) ? tempVar : L"127.0.0.1";
		int tempVar2 = MuGame.getAppSettings().getConnectServerPort();
		int defaultPort = MuGame::getAppSettings() == nullptr ? nullptr : (tempVar2 != nullptr) ? tempVar2 : 44405;
		_dialog->SetValues(defaultHost, std::to_wstring(defaultPort));

		progressCallback == nullptr ? nullptr : progressCallback->Invoke(L"UI ready", 1.0f);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await BaseScene::Load();
	}

	void ServerConfigScene::Update(GameTime *gameTime)
	{
		auto previousFocus = getFocusControl();
		BaseScene::Update(gameTime);

		if (getWorld() == nullptr && getStatus() == GameControlStatus::Ready)
		{
			if (getFocusControl() != previousFocus)
			{
				previousFocus == nullptr ? nullptr : previousFocus->OnBlur();
				getFocusControl() == nullptr ? nullptr : getFocusControl()->OnFocus();
			}

			getCursor() == nullptr ? nullptr : getCursor()->BringToFront();
			getDebugPanel() == nullptr ? nullptr : getDebugPanel()->BringToFront();
		}
	}

	void ServerConfigScene::OnSubmit(std::any sender, EventArgs *e)
	{
		_dialog->ClearError();

		auto host = _dialog->getHost() == L"" ? L"" : (StringHelper::trim(_dialog->getHost()) != nullptr) ? StringHelper::trim(_dialog->getHost()) : L"";
		auto portText = _dialog->getPortText() == L"" ? L"" : StringHelper::trim(_dialog->getPortText());

		if (StringHelper::isEmptyOrWhiteSpace(host))
		{
			_dialog->SetError(L"Please enter a valid host.");
			_dialog->FocusHost();
			return;
		}

		int port;
		if (!int::TryParse(portText, port) || port <= 0 || port > 65535)
		{
			_dialog->SetError(L"Please enter a port between 1 and 65535.");
			_dialog->FocusPort();
			return;
		}

		if (_submitted)
		{
			return; // prevent double-submit
		}
		_submitted = true;

		_logger == nullptr ? nullptr : _logger->LogInformation(L"ServerConfigScene: host={Host}, port={Port}", host, port);

		MuGame::getAppSettings()->setConnectServerHost(host);
		MuGame::getAppSettings()->setConnectServerPort(port);
		MuGame::PersistConnectSettings(host, port);

		auto network = MuGame::getNetwork();
		if (network != nullptr)
		{
			network->UpdateConnectServerSettings(host, port);
			_ = network->ForceReconnectToConnectServerAsync().ContinueWith([&] (std::any t)
			{
				if (t::Exception != nullptr)
				{
					_logger == nullptr ? nullptr : _logger->LogWarning(t::Exception, L"Failed to reconnect with updated server settings; continuing to LoginScene.");
				}
			});
		}

		LoginScene tempVar();
		MuGame::getInstance()->ChangeScene(&tempVar);
	}

	ServerConfigScene::~ServerConfigScene()
	{
		delete _logger;
		delete _dialog;
		delete _backgroundTexture;
		if (_dialog != nullptr)
		{
			_dialog->SubmitRequested->removeListener(L"OnSubmit");
		}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}

	void ServerConfigScene::Draw(GameTime *gameTime)
	{
		getGraphicsDevice()->Clear(getBackgroundColor());

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(GraphicsManager.Instance.Sprite, SpriteSortMode.Deferred, BlendState.AlphaBlend, SamplerState.LinearClamp, DepthStencilState.None, null, null, UiScaler.SpriteTransform))
		{
			SpriteBatchScope tempVar = SpriteBatchScope(GraphicsManager::getInstance()->getSprite(), SpriteSortMode::Deferred, BlendState::AlphaBlend, SamplerState::LinearClamp, DepthStencilState::None, nullptr, nullptr, std::make_optional(UiScaler::getSpriteTransform()));
			if (_backgroundTexture != nullptr)
			{
				Rectangle tempVar2(0, 0, UiScaler::getVirtualSize()->X, UiScaler::getVirtualSize()->Y);
				GraphicsManager::getInstance()->getSprite()->Draw(_backgroundTexture, &tempVar2, Color::White);
			}
			else
			{
				Rectangle tempVar3(0, 0, UiScaler::getVirtualSize()->X, UiScaler::getVirtualSize()->Y);
				GraphicsManager::getInstance()->getSprite()->Draw(GraphicsManager::getInstance()->getPixel(), &tempVar3, getBackgroundColor());
			}
		}

		// Darken the background a bit to make the dialog pop.
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(GraphicsManager.Instance.Sprite, SpriteSortMode.Deferred, BlendState.AlphaBlend, SamplerState.PointClamp, DepthStencilState.None, null, null, UiScaler.SpriteTransform))
		{
			SpriteBatchScope tempVar4 = SpriteBatchScope(GraphicsManager::getInstance()->getSprite(), SpriteSortMode::Deferred, BlendState::AlphaBlend, SamplerState::PointClamp, DepthStencilState::None, nullptr, nullptr, std::make_optional(UiScaler::getSpriteTransform()));
			Rectangle tempVar5(0, 0, UiScaler::getVirtualSize()->X, UiScaler::getVirtualSize()->Y);
			Color tempVar6(0, 0, 0, 160);
			GraphicsManager::getInstance()->getSprite()->Draw(GraphicsManager::getInstance()->getPixel(), &tempVar5, &tempVar6);
		}

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(GraphicsManager.Instance.Sprite, SpriteSortMode.Deferred, BlendState.AlphaBlend, SamplerState.PointClamp, DepthStencilState.None, null, null, UiScaler.SpriteTransform))
		{
			SpriteBatchScope tempVar7 = SpriteBatchScope(GraphicsManager::getInstance()->getSprite(), SpriteSortMode::Deferred, BlendState::AlphaBlend, SamplerState::PointClamp, DepthStencilState::None, nullptr, nullptr, std::make_optional(UiScaler::getSpriteTransform()));
			auto controls = getControls()->GetSnapshot();
			for (int i = 0; i < controls->Count; i++)
			{
				auto ctrl = controls[i];
				if (ctrl == nullptr || ctrl == getWorld() || !ctrl->Visible)
				{
					continue;
				}

				ctrl->Draw(gameTime);
			}
		}
	}

	std::wstring ServerConfigDialog::getHost() const
	{
		return _hostInput->getValue();
	}

	void ServerConfigDialog::setHost(const std::wstring &value)
	{
		_hostInput->setValue((value != nullptr) ? value : L"");
	}

	std::wstring ServerConfigDialog::getPortText() const
	{
		return _portInput->getValue();
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
