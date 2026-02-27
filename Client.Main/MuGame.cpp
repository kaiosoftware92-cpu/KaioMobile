//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MuGame.h"
#include "Controllers/TaskScheduler.h"
#include "Constants.h"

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

MuGame *MuGame::Instance;
System::Random *MuGame::Random = new Random();
IConfiguration *MuGame::AppConfiguration;
ILoggerFactory *MuGame::AppLoggerFactory;
MuOnlineSettings *MuGame::AppSettings;
NetworkManager *MuGame::Network;
std::wstring MuGame::ConfigDirectory;
int MuGame::FrameIndex = 0;
const std::wstring MuGame::LocalSettingsFileName = L"appsettings.local.json";
Controllers::TaskScheduler *MuGame::_taskScheduler;
ConcurrentQueue<IMainThreadAction*> *const MuGame::_mainThreadActions = new ConcurrentQueue<IMainThreadAction*>();

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public QueuedAction(System.Action action)
	MuGame::QueuedAction::QueuedAction(std::function<void()> action) : _action((action != nullptr) ? action : throw std::invalid_argument("action"))
	{
	}

	void MuGame::QueuedAction::Invoke()
	{
		_action();
	}

	MuGame *MuGame::getInstance()
	{
		return Instance;
	}

	void MuGame::setInstance(MuGame *value)
	{
		Instance = value;
	}

	System::Random *MuGame::getRandom()
	{
		return Random;
	}

	IConfiguration *MuGame::getAppConfiguration()
	{
		return AppConfiguration;
	}

	void MuGame::setAppConfiguration(IConfiguration *value)
	{
		AppConfiguration = value;
	}

	ILoggerFactory *MuGame::getAppLoggerFactory()
	{
		return AppLoggerFactory;
	}

	void MuGame::setAppLoggerFactory(ILoggerFactory *value)
	{
		AppLoggerFactory = value;
	}

	MuOnlineSettings *MuGame::getAppSettings()
	{
		return AppSettings;
	}

	void MuGame::setAppSettings(MuOnlineSettings *value)
	{
		AppSettings = value;
	}

	NetworkManager *MuGame::getNetwork()
	{
		return Network;
	}

	void MuGame::setNetwork(NetworkManager *value)
	{
		Network = value;
	}

	std::wstring MuGame::getConfigDirectory()
	{
		return ConfigDirectory;
	}

	void MuGame::setConfigDirectory(const std::wstring &value)
	{
		ConfigDirectory = value;
	}

	std::wstring MuGame::getLocalSettingsPath()
	{
		std::wstring tempVar = getConfigDirectory();
		return FileSystem::combine((tempVar != nullptr) ? tempVar : AppContext::BaseDirectory, LocalSettingsFileName);
	}

	Controllers::TaskScheduler *MuGame::getTaskScheduler()
	{
		return _taskScheduler;
	}

	int MuGame::getFrameIndex()
	{
		return FrameIndex;
	}

	void MuGame::setFrameIndex(int value)
	{
		FrameIndex = value;
	}

	BaseScene *MuGame::getActiveScene() const
	{
		return ActiveScene;
	}

	void MuGame::setActiveScene(BaseScene *value)
	{
		ActiveScene = value;
	}

	int MuGame::getWidth() const
	{
		return _graphics->PreferredBackBufferWidth;
	}

	int MuGame::getHeight() const
	{
		return _graphics->PreferredBackBufferHeight;
	}

	GameWindow *MuGame::getGameWindow() const
	{
		return this->Window;
	}

	MouseState *MuGame::getPrevMouseState() const
	{
		return PrevMouseState;
	}

	void MuGame::setPrevMouseState(MouseState *value)
	{
		PrevMouseState = value;
	}

	MouseState *MuGame::getMouse() const
	{
		return Mouse;
	}

	void MuGame::setMouse(MouseState *value)
	{
		Mouse = value;
	}

	MouseState *MuGame::getPrevUiMouseState() const
	{
		return PrevUiMouseState;
	}

	void MuGame::setPrevUiMouseState(MouseState *value)
	{
		PrevUiMouseState = value;
	}

	MouseState *MuGame::getUiMouseState() const
	{
		return UiMouseState;
	}

	void MuGame::setUiMouseState(MouseState *value)
	{
		UiMouseState = value;
	}

	Point *MuGame::getUiMousePosition() const
	{
		return UiMousePosition;
	}

	void MuGame::setUiMousePosition(Point *value)
	{
		UiMousePosition = value;
	}

	KeyboardState *MuGame::getPrevKeyboard() const
	{
		return PrevKeyboard;
	}

	void MuGame::setPrevKeyboard(KeyboardState *value)
	{
		PrevKeyboard = value;
	}

	KeyboardState *MuGame::getKeyboard() const
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
