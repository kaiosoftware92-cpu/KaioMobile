//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BaseScene.h"
#include "../Controls/UI/CursorControl.h"
#include "../Constants.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Xna::Framework::Input::Touch;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Scenes
{

	WorldControl *BaseScene::getWorld() const
	{
		return World;
	}

	void BaseScene::setWorld(WorldControl *value)
	{
		World = value;
	}

	CursorControl *BaseScene::getCursor() const
	{
		return Cursor;
	}

	GameControl *BaseScene::getMouseControl() const
	{
		return MouseControl;
	}

	void BaseScene::setMouseControl(GameControl *value)
	{
		MouseControl = value;
	}

	GameControl *BaseScene::getMouseHoverControl() const
	{
		return MouseHoverControl;
	}

	void BaseScene::setMouseHoverControl(GameControl *value)
	{
		MouseHoverControl = value;
	}

	GameControl *BaseScene::getFocusControl() const
	{
		return FocusControl;
	}

	void BaseScene::setFocusControl(GameControl *value)
	{
		FocusControl = value;
	}

	DebugPanel *BaseScene::getDebugPanel() const
	{
		return DebugPanel;
	}

	WorldObject *BaseScene::getMouseHoverObject() const
	{
		return MouseHoverObject;
	}

	void BaseScene::setMouseHoverObject(WorldObject *value)
	{
		MouseHoverObject = value;
	}

	bool BaseScene::getIsMouseHandledByUI() const
	{
		return IsMouseHandledByUI;
	}

	void BaseScene::setIsMouseHandledByUI(bool value)
	{
		IsMouseHandledByUI = value;
	}

	bool BaseScene::getIsMouseInputConsumedThisFrame() const
	{
		return IsMouseInputConsumedThisFrame;
	}

	void BaseScene::setIsMouseInputConsumedThisFrame(bool value)
	{
		IsMouseInputConsumedThisFrame = value;
	}

	bool BaseScene::getIsKeyboardEnterConsumedThisFrame() const
	{
		return IsKeyboardEnterConsumedThisFrame;
	}

	void BaseScene::setIsKeyboardEnterConsumedThisFrame(bool value)
	{
		IsKeyboardEnterConsumedThisFrame = value;
	}

	bool BaseScene::getIsKeyboardEscapeConsumedThisFrame() const
	{
		return IsKeyboardEscapeConsumedThisFrame;
	}

	void BaseScene::setIsKeyboardEscapeConsumedThisFrame(bool value)
	{
		IsKeyboardEscapeConsumedThisFrame = value;
	}

	BaseScene::BaseScene()
	{
		setAutoViewSize(false);
		setViewSize(new(UiScaler::getVirtualSize()->X, UiScaler::getVirtualSize()->Y));

		DebugPanel *tempVar = new DebugPanel();
		tempVar->setVisible(Constants::SHOW_DEBUG_PANEL);
		getControls()->Add(DebugPanel = tempVar);
		CursorControl tempVar2();
		getControls()->Add(Cursor = &tempVar2);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was passed to a method or constructor. Handle memory management manually.
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public virtual async Task InitializeWithProgressReporting(System.Action<string, float> progressCallback)
	Task *BaseScene::InitializeWithProgressReporting(std::function<void(const std::wstring&, float)> progressCallback)
	{
		if (getStatus() != GameControlStatus::NonInitialized)
		{
			return;
		}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		void Report(string message, float progress)
	//			{
	//				progressCallback == nullptr ? nullptr : progressCallback.Invoke(message, progress);
	//			}

		try
		{
			setStatus(GameControlStatus::Initializing);
			Report(StringHelper::formatSimple(L"Initializing {0}...", GetType()->Name), 0.05f);

			auto controlsToInitialize = getControls()->Where([&] (std::any c)
			{
				return c->Status == GameControlStatus::NonInitialized;
			})->ToArray();
			if (controlsToInitialize.Any())
			{
				// This part is usually very fast, so one report is fine.
				// If individual controls become heavy, this might need more detail.
				Report(StringHelper::formatSimple(L"Initializing UI Controls for {0}...", GetType()->Name), 0.10f);
				auto controlTasks = std::vector<Task*>(controlsToInitialize.size());
				for (auto control : controlsToInitialize)
				{
					controlTasks.push_back(control->Initialize());
				}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				await Task::WhenAll(controlTasks);
				Report(StringHelper::formatSimple(L"UI Controls Initialized for {0}.", GetType()->Name), 0.15f);
			}
			else
			{
				Report(StringHelper::formatSimple(L"No new UI Controls to initialize for {0}.", GetType()->Name), 0.15f);
			}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await LoadSceneContentWithProgress(progressCallback);

			Report(StringHelper::formatSimple(L"Finalizing {0}...", GetType()->Name), 0.95f);
			AfterLoad();

			setStatus(GameControlStatus::Ready);
			Report(StringHelper::formatSimple(L"{0} Ready.", GetType()->Name), 1.0f);
		}
		catch (const std::runtime_error &e)
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(std::wstring::Format(L"Error during InitializeWithProgressReporting for {0}: {1}{2}{3}", GetType()->Name, e.what(), L"\r\n", e.StackTrace));
			setStatus(GameControlStatus::Error);
			Report(StringHelper::formatSimple(L"Error initializing {0}: {1}", GetType()->Name, e.what()), 1.0f);
			throw;
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected virtual async Task LoadSceneContentWithProgress(System.Action<string, float> progressCallback)
	Task *BaseScene::LoadSceneContentWithProgress(std::function<void(const std::wstring&, float)> progressCallback)
	{
		// Base implementation calls the old Load method and reports basic progress
		progressCallback == nullptr ? nullptr : progressCallback->Invoke(StringHelper::formatSimple(L"Loading content for {0}...", GetType()->Name), 0.2f); // Generic start
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await Load(); // Calls existing Load method of the derived scene
		progressCallback == nullptr ? nullptr : progressCallback->Invoke(StringHelper::formatSimple(L"Content loaded for {0}.", GetType()->Name), 0.9f); // Generic end
	}

	void BaseScene::Update(GameTime *gameTime)
	{
		auto currentFocusControl = getFocusControl();
		auto currentMouseControl = getMouseControl();

		setMouseControl(nullptr);
		setMouseHoverObject(nullptr);
		setIsMouseInputConsumedThisFrame(false);
		setIsKeyboardEnterConsumedThisFrame(false);
		setIsKeyboardEscapeConsumedThisFrame(false);

		// Determine MouseHoverControl and MouseControl for the scene
		// Iterate UI controls (children of BaseScene) in reverse order (topmost first)

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
