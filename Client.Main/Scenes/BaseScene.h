#pragma once

#include "../MuGame.h"
#include <string>
#include <vector>
#include <stdexcept>
#include <functional>
#include <type_traits>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class CursorControl;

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
	class BaseScene : public GameControl
	{
	private:
		WorldControl *World;
		CursorControl *Cursor;
		GameControl *MouseControl;
		GameControl *MouseHoverControl;
		GameControl *FocusControl;
		DebugPanel *DebugPanel;
		WorldObject *MouseHoverObject;
		bool IsMouseHandledByUI = false;
		bool IsMouseInputConsumedThisFrame = false;
		bool IsKeyboardEnterConsumedThisFrame = false;
		bool IsKeyboardEscapeConsumedThisFrame = false;

	public:
		virtual ~BaseScene()
		{
			delete _logger;
		}

		WorldControl *getWorld() const;
		void setWorld(WorldControl *value);

		CursorControl *getCursor() const;
		GameControl *getMouseControl() const;
		void setMouseControl(GameControl *value);
		GameControl *getMouseHoverControl() const;
		void setMouseHoverControl(GameControl *value);
		GameControl *getFocusControl() const;
		void setFocusControl(GameControl *value);
		DebugPanel *getDebugPanel() const;

		WorldObject *getMouseHoverObject() const;
		void setMouseHoverObject(WorldObject *value);
		bool getIsMouseHandledByUI() const;
		void setIsMouseHandledByUI(bool value);
		bool getIsMouseInputConsumedThisFrame() const;
		void setIsMouseInputConsumedThisFrame(bool value);
		bool getIsKeyboardEnterConsumedThisFrame() const;
		void setIsKeyboardEnterConsumedThisFrame(bool value);
		bool getIsKeyboardEscapeConsumedThisFrame() const;
		void setIsKeyboardEscapeConsumedThisFrame(bool value);

	private:
		ILogger *_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<BaseScene*>();

	public:
		BaseScene();

		template<typename T>
		void ChangeWorld()
		{
			static_assert(std::is_base_of<WorldControl, T>::value && std::is_default_constructible<T>::value, L"T must inherit from WorldControl and requires default-constructible elements");

			Task::Run([&] ()
			{
				ChangeWorldAsync<T>();
			})->ConfigureAwait(false);
		}

		template<typename T>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task ChangeWorldAsync<T>(System.Action<string, float> progressCallback = null) where T : WorldControl, new()
		Task *ChangeWorldAsync(std::function<void(const std::wstring&, float)> progressCallback = nullptr)
		{
		static_assert(std::is_base_of<WorldControl, T>::value && std::is_default_constructible<T>::value, L"T must inherit from WorldControl and requires default-constructible elements");
			progressCallback == nullptr ? nullptr : (progressCallback->Invoke(L"Disposing previous world...", 0.0f * (progressCallback == nullptr ? 1.0f : 1.0f))); // Progress for this step
			getWorld() == nullptr ? nullptr : getWorld()->Dispose();

			progressCallback == nullptr ? nullptr : (progressCallback->Invoke(StringHelper::formatSimple(L"Creating World {0}...", typeid(T)->Name), 0.1f * (progressCallback == nullptr ? 1.0f : 1.0f)));
			auto newWorld = T();
			getControls()->Add(newWorld);

			progressCallback == nullptr ? nullptr : (progressCallback->Invoke(StringHelper::formatSimple(L"Initializing World {0}...", typeid(T)->Name), 0.2f * (progressCallback == nullptr ? 1.0f : 1.0f)));
			// If WorldControl needs fine-grained progress, it would need InitializeWithProgressReporting too.
			// For now, its Initialize() is treated as one block.
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await newWorld->Initialize();

			setWorld(newWorld);
			progressCallback == nullptr ? nullptr : (progressCallback->Invoke(StringHelper::formatSimple(L"World {0} Ready.", typeid(T)->Name), 1.0f * (progressCallback == nullptr ? 1.0f : 1.0f)));

			delete getDebugPanel();

//C# TO C++ CONVERTER TODO TASK: A 'delete newWorld' statement was not added since newWorld was passed to a method or constructor. Handle memory management manually.
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public virtual async Task InitializeWithProgressReporting(System.Action<string, float> progressCallback)
		virtual Task *InitializeWithProgressReporting(std::function<void(const std::wstring&, float)> progressCallback);

	protected:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected virtual async Task LoadSceneContentWithProgress(System.Action<string, float> progressCallback)
		virtual Task *LoadSceneContentWithProgress(std::function<void(const std::wstring&, float)> progressCallback);

	public:
		void Update(GameTime *gameTime) override;

		void FocusControlIfInteractive(GameControl *control);

		void SetMouseInputConsumed();

		void ConsumeKeyboardEnter();

		void ConsumeKeyboardEscape();

		void Draw(GameTime *gameTime) override;
	};
}
