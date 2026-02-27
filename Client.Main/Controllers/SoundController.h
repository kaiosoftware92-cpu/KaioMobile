#pragma once

#include "../MuGame.h"
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <mutex>
#include "stringhelper.h"
#include "tangible_filesystem.h"

// File: SoundController.cs
using namespace Microsoft::Xna::Framework::Audio;
using namespace NLayer;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Controllers
{
	class SoundController
	{
	private:
		static SoundController *Instance;

	public:
		static SoundController *getInstance();
		static void setInstance(SoundController *value);

	private:
		std::unordered_map<std::wstring, SoundEffect*> _soundEffectCache = std::unordered_map<std::wstring, SoundEffect*>();
		SoundEffectInstance *_activeBackgroundMusicInstance;
		std::wstring _currentBackgroundMusicPath;
		SoundEffectInstance *_activeAmbientSoundInstance;
		std::wstring _currentAmbientSoundPath;
		std::unordered_set<std::wstring> _failedPaths = std::unordered_set<std::wstring>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<string, Task<SoundEffect>> _soundEffectLoadTasks = new Dictionary<string, Task<SoundEffect>>(StringComparer.OrdinalIgnoreCase);
		std::unordered_map<std::wstring, Task<SoundEffect*>*> _soundEffectLoadTasks = std::unordered_map<std::wstring, Task<SoundEffect*>*>(StringComparer::OrdinalIgnoreCase);
		std::mutex _soundCacheLock;
		int _backgroundMusicRequestId = 0;

	private:
		class ManagedLoopData final
		{
		public:
			SoundEffectInstance *Instance;
			float BaseVolume = 0;
			virtual ~ManagedLoopData()
			{
				delete Instance;
			}

		};

	private:
		class RecentPlayInfo final
		{
		public:
			double LastTimeMs = 0;
			float LastVolume = 0;
		};

	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<string, ManagedLoopData> _managedLoopingInstances = new Dictionary<string, ManagedLoopData>();
		std::unordered_map<std::wstring, ManagedLoopData*> _managedLoopingInstances = std::unordered_map<std::wstring, ManagedLoopData*>();
		ILogger *_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<SoundController*>();
		Stopwatch *const _playStopwatch = Stopwatch::StartNew();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<string, RecentPlayInfo> _recentOneShots = new Dictionary<string, RecentPlayInfo>(StringComparer.OrdinalIgnoreCase);
		std::unordered_map<std::wstring, RecentPlayInfo*> _recentOneShots = std::unordered_map<std::wstring, RecentPlayInfo*>(StringComparer::OrdinalIgnoreCase);
		std::mutex _recentOneShotsLock;
		static constexpr double OneShotMinIntervalMs = 120.0; // prevent identical bursts stacking on the same frame
		static constexpr float OneShotVolumeSlack = 0.05f; // allow slightly louder instances to break through the throttle

		SoundController();

	public:
		void StopBackgroundMusic();

	private:
		void StopBackgroundMusicInstance();

	public:
		void PlayBackgroundMusic(const std::wstring &relativePath);

		void PreloadBackgroundMusic(const std::wstring &relativePath);

		void StopAmbientSound();

		void PlayAmbientSound(const std::wstring &relativePath);

		/// <summary>
		/// Preloads a sound effect into the cache to avoid loading delays during playback.
		/// This is a new, more generic method name.
		/// </summary>
		void PreloadSound(const std::wstring &relativePath);

		/// <summary>
		/// Plays a sound effect with volume attenuation based on distance.
		/// Can be looped if 'loop' parameter is true.
		/// </summary>
		void PlayBufferWithAttenuation(const std::wstring &relativePath, Vector3 *sourcePosition, Vector3 *listenerPosition, float maxDistance = 1000.0f, bool loop = false);

		void PlayBuffer(const std::wstring &relativePath);

		void ApplyBackgroundMusicVolume();

		void ApplySoundEffectsVolume();

	private:
		void UpdateManagedLoopVolume(ManagedLoopData *managed);

		SoundEffect *LoadSoundEffectData(const std::wstring &fullPath);

		std::vector<unsigned char> LoadMp3PcmData(const std::wstring &filePath, int &sampleRate, int &channels);

	public:
		void ClearSoundCaches();

		~SoundController();

	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task PlayBackgroundMusicAsync(string relativePath, int requestId)
		Task *PlayBackgroundMusicAsync(const std::wstring &relativePath, int requestId);

		Task<SoundEffect*> *LoadSoundEffectDataAsync(const std::wstring &fullPath);

		SoundEffect *GetCachedSoundEffect(const std::wstring &cacheKey);

		void CacheSoundEffect(const std::wstring &cacheKey, SoundEffect *effect);

		bool IsFailedPath(const std::wstring &cacheKey);

		void MarkFailedPath(const std::wstring &cacheKey);

		bool ShouldThrottleOneShot(const std::wstring &cacheKey, float finalVolume);
	};
}
