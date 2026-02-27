#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <stdexcept>
#include <any>
#include <typeinfo>
#include <functional>
#include "exceptionhelper.h"
#include <type_traits>
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controllers { class TaskScheduler; }
namespace Client::Main { class IMainThreadAction; }

using namespace Client::Main::Configuration;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Data;
using namespace Client::Main::Graphics;
using namespace Client::Main::Networking;
using namespace Client::Main::Scenes;
using namespace Microsoft::Extensions::Configuration;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Xna::Framework::Input::Touch;


namespace Client::Main
{
	class MuGame : public Game
	{
	private:
		static MuGame *Instance;
		static System::Random *Random;
		static IConfiguration *AppConfiguration;
		static ILoggerFactory *AppLoggerFactory;
		static MuOnlineSettings *AppSettings;
		static NetworkManager *Network;
		static std::wstring ConfigDirectory;
		static int FrameIndex;
		BaseScene *ActiveScene;
		MouseState *PrevMouseState;
		MouseState *Mouse;
		MouseState *PrevUiMouseState;
		MouseState *UiMouseState;
		Point *UiMousePosition;
		KeyboardState *PrevKeyboard;
		KeyboardState *Keyboard;
		TouchCollection *PrevTouchState;
		TouchCollection *Touch;
		Point *UiTouchPosition;
		Ray *MouseRay;
		Vector2 *MouseInBackBuffer;
		GameTime *GameTime;
		DepthStencilState *DisableDepthMask = new DepthStencilState {DepthBufferEnable = true, DepthBufferWriteEnable = false};

		static const std::wstring LocalSettingsFileName;
		// Static Fields
		static Controllers::TaskScheduler *_taskScheduler;
		static ConcurrentQueue<IMainThreadAction*> *const _mainThreadActions;

	private:
		class IMainThreadAction
		{
		public:
			virtual void Invoke() = 0;
		};

	private:
		template<>
		class QueuedAction final<void> : public IMainThreadAction
		{
		private:
			const std::function<void()> _action;

		public:
			virtual ~QueuedAction()
			{
				delete _state;
			}

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public QueuedAction(System.Action action)
			QueuedAction(std::function<void()> action);

			void Invoke() override;
		};

	private:
		template<typename TState>
		class QueuedAction final : public IMainThreadAction
		{
		private:
			const std::function<void(TState)> _action;
			const TState _state;

		public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public QueuedAction(System.Action<TState> action, TState state)
			QueuedAction(std::function<void(TState)> action, TState state) : _action((action != nullptr) ? action : throw std::invalid_argument("action")), _state(state)
			{
			}

			void Invoke() override
			{
				_action(_state);
			}
		};

		// Static Properties
	public:
		virtual ~MuGame()
		{
			this->Dispose(true);

			delete _graphics;
			delete _logger;
			delete _lastEffectTargetSize;
			delete _cachedEffectOrtho;
			delete _cachedEffectResolution;
			delete _lastValidMouseInBackBuffer;
		}

		static MuGame *getInstance();
		static void setInstance(MuGame *value);
		static System::Random *getRandom();
		static IConfiguration *getAppConfiguration();
		static void setAppConfiguration(IConfiguration *value);
		static ILoggerFactory *getAppLoggerFactory();
		static void setAppLoggerFactory(ILoggerFactory *value);
		static MuOnlineSettings *getAppSettings();
		static void setAppSettings(MuOnlineSettings *value);
		static NetworkManager *getNetwork();
		static void setNetwork(NetworkManager *value);
		static std::wstring getConfigDirectory();
		static void setConfigDirectory(const std::wstring &value);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
