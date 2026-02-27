//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "LoadScene.h"
#include "../MuGame.h"
#include "ServerConfigScene.h"
#include "LoginScene.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Data;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Worlds;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Scenes
{

const TimeSpan LoadScene::HttpTimeout = TimeSpan::FromMinutes(30);
const TimeSpan LoadScene::SpeedUpdateInterval = TimeSpan::FromMilliseconds(300);

	int LoadScene::getMaxParallelChunks()
	{
		return getIsAndroid() ? 4 : 6;
	}

	bool LoadScene::getIsAndroid()
	{
		return OperatingSystem::IsAndroid();
	}

Lazy<HttpClient*> *const LoadScene::MetadataClient = new Lazy<HttpClient*>(CreateMetadataClient, LazyThreadSafetyMode::ExecutionAndPublication);
Lazy<HttpClient*> *const LoadScene::DownloadClient = new Lazy<HttpClient*>(CreateDownloadClient, LazyThreadSafetyMode::ExecutionAndPublication);

	std::wstring LoadScene::DownloadProgress::getStatusText() const
	{
		return StatusText;
	}

	void LoadScene::DownloadProgress::setStatusText(const std::wstring &value)
	{
		StatusText = value;
	}

	float LoadScene::DownloadProgress::getProgress() const
	{
		return Progress;
	}

	void LoadScene::DownloadProgress::setProgress(float value)
	{
		Progress = value;
	}

	long long LoadScene::DownloadProgress::getDownloadedBytes() const
	{
		return DownloadedBytes;
	}

	void LoadScene::DownloadProgress::setDownloadedBytes(long long value)
	{
		DownloadedBytes = value;
	}

	long long LoadScene::DownloadProgress::getTotalBytes() const
	{
		return TotalBytes;
	}

	void LoadScene::DownloadProgress::setTotalBytes(long long value)
	{
		TotalBytes = value;
	}

	double LoadScene::DownloadProgress::getSpeedBytesPerSecond() const
	{
		return SpeedBytesPerSecond;
	}

	void LoadScene::DownloadProgress::setSpeedBytesPerSecond(double value)
	{
		SpeedBytesPerSecond = value;
	}

	std::optional<TimeSpan> LoadScene::DownloadProgress::getEstimatedTimeRemaining() const
	{
		return EstimatedTimeRemaining;
	}

	void LoadScene::DownloadProgress::setEstimatedTimeRemaining(const std::optional<TimeSpan> &value)
	{
		EstimatedTimeRemaining = value;
	}

	bool LoadScene::DownloadProgress::getIsDownloading() const
	{
		return IsDownloading;
	}

	void LoadScene::DownloadProgress::setIsDownloading(bool value)
	{
		IsDownloading = value;
	}

	HttpClient *LoadScene::CreateMetadataClient()
	{
		auto handler = new HttpClientHandler();
		handler->AutomaticDecompression = DecompressionMethods::None;
		handler->AllowAutoRedirect = true;
		handler->MaxAutomaticRedirections = 5;

	#if defined(DEBUG)
		handler->ServerCertificateCustomValidationCallback = [&] (_, _, _, _)
		{
			true;
		};
	#endif

		auto client = new HttpClient(handler);
		client->Timeout = TimeSpan::FromSeconds(30);

		ProductInfoHeaderValue tempVar(L"MuClient", L"1.0");
		client->DefaultRequestHeaders->UserAgent->Add(&tempVar);

//C# TO C++ CONVERTER TODO TASK: A 'delete client' statement was not added since client was used in a 'return' or 'throw' statement.
//C# TO C++ CONVERTER TODO TASK: A 'delete handler' statement was not added since handler was passed to a method or constructor. Handle memory management manually.
		return client;
	}

	HttpClient *LoadScene::CreateDownloadClient()
	{
		auto handler = new HttpClientHandler();
		handler->AutomaticDecompression = DecompressionMethods::None;
		handler->AllowAutoRedirect = true;
		handler->MaxAutomaticRedirections = 5;
		handler->MaxConnectionsPerServer = getMaxParallelChunks() + 2;

	#if defined(DEBUG)
		handler->ServerCertificateCustomValidationCallback = [&] (_, _, _, _)
		{
			true;
		};
	#endif

		auto client = new HttpClient(handler);
		client->Timeout = HttpTimeout;

		ProductInfoHeaderValue tempVar(L"MuClient", L"1.0");
		client->DefaultRequestHeaders->UserAgent->Add(&tempVar);
		client->DefaultRequestHeaders->Connection->Add(L"keep-alive");

		// Don't ask for compressed content - we want raw bytes
		// (If server sends compressed anyway, Content-Length will match)

//C# TO C++ CONVERTER TODO TASK: A 'delete client' statement was not added since client was used in a 'return' or 'throw' statement.
//C# TO C++ CONVERTER TODO TASK: A 'delete handler' statement was not added since handler was passed to a method or constructor. Handle memory management manually.
		return client;
	}

	LoadScene::LoadScene()
	{
		_loadingCts = new CancellationTokenSource();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *LoadScene::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await BaseScene::Load();

		try
		{
			_backgroundTexture = MuGame::getInstance()->Content->Load<Texture2D*>(L"Background");
		}
		catch (const std::runtime_error &ex)
		{
			Debug::WriteLine(StringHelper::formatSimple(L"[LoadScene] Background load failed: {0}", ex.what()));
		}

		_pixelTexture = new Texture2D(getGraphicsDevice(), 1, 1);
		_pixelTexture->SetData(std::vector<std::any> {Color::White});

		InitializeGraphics();
		_progressBar = new ProgressBarControl();
		_progressBar->setShowStats(true);
		getControls()->Add(_progressBar);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await InitializeWorld();
	}

	void LoadScene::InitializeGraphics()
	{
		_basicEffect = new BasicEffect(getGraphicsDevice());
		_basicEffect->VertexColorEnabled = true;
		_basicEffect->TextureEnabled = false;
		_basicEffect->Projection = Matrix::CreateOrthographicOffCenter(0, UiScaler::getVirtualSize()->X, UiScaler::getVirtualSize()->Y, 0, 0, 1);
		_basicEffect->View = Matrix::Identity;
		_basicEffect->World = Matrix::Identity;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task InitializeWorld()
	Task *LoadScene::InitializeWorld()
	{
		auto loadWorld = new LoadWorld();
		getControls()->Add(loadWorld);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await loadWorld->Initialize();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
