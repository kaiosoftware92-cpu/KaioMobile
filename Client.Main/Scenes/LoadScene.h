#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BaseScene.h"
#include "../Constants.h"
#include <string>
#include <vector>
#include <stdexcept>
#include <any>
#include <typeinfo>
#include <functional>
#include <optional>
#include <mutex>
#include "exceptionhelper.h"
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class DownloadProgress; }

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
	class LoadScene : public BaseScene
	{
//		#region Constants & Configuration

		// Download tuning - balanced for all platforms
	private:
		static constexpr int ChunkSize = 2 * 1024 * 1024; // 2 MB per chunk (safer for mobile)
		static constexpr int BufferSize = 128 * 1024; // 128 KB read buffer
		static constexpr int MaxRetryAttempts = 3;
		static constexpr int RetryDelayMs = 1000;

		static const TimeSpan HttpTimeout;
		static const TimeSpan SpeedUpdateInterval;

		// Parallel chunks based on platform
		static int getMaxParallelChunks();

		// UI Layout
		static constexpr int ProgressBarHeight = 24;
		static constexpr int ProgressBarMargin = 60;
		static constexpr int ProgressBarBottomOffset = 80;

//		#endregion

//		#region Platform Detection

		static bool getIsAndroid();

//		#endregion

//		#region Fields

		// Separate clients for metadata vs download (no decompression for downloads!)
		static Lazy<HttpClient*> *const MetadataClient;
		static Lazy<HttpClient*> *const DownloadClient;

		Texture2D *_backgroundTexture;
		Texture2D *_pixelTexture;
		BasicEffect *_basicEffect;
		ProgressBarControl *_progressBar;

		std::mutex _progressLock;
		DownloadProgress *_currentProgress = new DownloadProgress();

		CancellationTokenSource *_loadingCts;
		bool _isDisposed = false;

		const std::wstring _dataPathUrl = Constants::DataPathUrl;

		// Speed calculation with sliding window
		ConcurrentQueue<(long long Ticks, long long Bytes)*> *const _speedSamples = new ConcurrentQueue<(long long Ticks, long long Bytes)*>();
		static constexpr int MaxSpeedSamples = 12;

//		#endregion

//		#region Progress Data

	private:
		class DownloadProgress final
		{
		private:
			std::wstring StatusText = L"Initializing...";
			float Progress = 0;
			long long DownloadedBytes = 0;
			long long TotalBytes = 0;
			double SpeedBytesPerSecond = 0;
			std::optional<TimeSpan> EstimatedTimeRemaining;
			bool IsDownloading = false;

		public:
			std::wstring getStatusText() const;
			void setStatusText(const std::wstring &value);
			float getProgress() const;
			void setProgress(float value);
			long long getDownloadedBytes() const;
			void setDownloadedBytes(long long value);
			long long getTotalBytes() const;
			void setTotalBytes(long long value);
			double getSpeedBytesPerSecond() const;
			void setSpeedBytesPerSecond(double value);
			std::optional<TimeSpan> getEstimatedTimeRemaining() const;
			void setEstimatedTimeRemaining(const std::optional<TimeSpan> &value);
			bool getIsDownloading() const;
			void setIsDownloading(bool value);
		};

//		#endregion

//		#region HttpClient Configuration

		/// <summary>
		/// Client for HEAD requests and metadata - can use compression
		/// </summary>
	private:
		static HttpClient *CreateMetadataClient();

		/// <summary>
		/// Client for actual file downloads - NO decompression to get accurate byte counts
		/// </summary>
		static HttpClient *CreateDownloadClient();

//		#endregion

//		#region Lifecycle

	public:
		LoadScene();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		void InitializeGraphics();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task InitializeWorld()
		Task *InitializeWorld();

	public:
		void AfterLoad() override;

//		#endregion

//		#region Core Loading Logic

	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task PerformInitialLoadAndTransitionAsync()
		Task *PerformInitialLoadAndTransitionAsync();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task DownloadAndExtractAssetsAsync(string localZip, string extractPath, CancellationToken ct)
		Task *DownloadAndExtractAssetsAsync(const std::wstring &localZip, const std::wstring &extractPath, CancellationToken ct);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task TransitionToNextSceneAsync(CancellationToken ct)
		Task *TransitionToNextSceneAsync(CancellationToken ct);

//		#endregion

//		#region Download Implementation

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task DownloadFileAsync(string url, string destination, CancellationToken ct)
		Task *DownloadFileAsync(const std::wstring &url, const std::wstring &destination, CancellationToken ct);

//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		private async Task<(long Size, bool SupportsRanges)> GetFileInfoAsync(string url, CancellationToken ct)
//		{
//			try
//			{
//				using var request = new HttpRequestMessage(HttpMethod.Head, url);
//				using var response = await MetadataClient.Value.SendAsync(request, ct);
//				response.EnsureSuccessStatusCode();
//
//				long size = response.Content.Headers.ContentLength ?? -1;
//				bool ranges = response.Headers.AcceptRanges.Contains("bytes");
//
//				return (size, ranges);
//			}
//			catch (Exception ex)
//			{
//				Debug.WriteLine(string.Format("[LoadScene] HEAD request failed: {0}", ex.Message));
//				return (-1, false);
//			}
//		}

//		#endregion

//		#region Sequential Download

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task DownloadSequentialAsync(string url, string destination, long expectedSize, CancellationToken ct)
		Task *DownloadSequentialAsync(const std::wstring &url, const std::wstring &destination, long long expectedSize, CancellationToken ct);

//		#endregion

//		#region Parallel Chunked Download

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task DownloadParallelAsync(string url, string destination, long totalSize, CancellationToken ct)
		Task *DownloadParallelAsync(const std::wstring &url, const std::wstring &destination, long long totalSize, CancellationToken ct);

	private:
		class ChunkInfo final
		{
		private:
			int Index = 0;
			long long Start = 0;
			long long End = 0;
			long long Size = 0;

		public:
			int getIndex() const;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
