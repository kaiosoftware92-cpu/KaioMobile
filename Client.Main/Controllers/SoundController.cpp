//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "SoundController.h"
#include "../Constants.h"

using namespace Microsoft::Xna::Framework::Audio;
using namespace NLayer;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Controllers
{

SoundController *SoundController::Instance = new SoundController();

	SoundController *SoundController::getInstance()
	{
		return Instance;
	}

	void SoundController::setInstance(SoundController *value)
	{
		Instance = value;
	}

	SoundController::SoundController()
	{
		SoundEffect->MasterVolume = MathHelper::Clamp(Constants::SOUND_EFFECTS_VOLUME / 100.0f, 0.0f, 1.0f);
	}

	void SoundController::StopBackgroundMusic()
	{
		Interlocked::Increment(_backgroundMusicRequestId);
		StopBackgroundMusicInstance();
	}

	void SoundController::StopBackgroundMusicInstance()
	{
		_activeBackgroundMusicInstance == nullptr ? nullptr : _activeBackgroundMusicInstance->Stop(true);
		_activeBackgroundMusicInstance == nullptr ? nullptr : _activeBackgroundMusicInstance->Dispose();
		_activeBackgroundMusicInstance = nullptr;
		_currentBackgroundMusicPath = L"";
	}

	void SoundController::PlayBackgroundMusic(const std::wstring &relativePath)
	{
		if (!Constants::BACKGROUND_MUSIC || relativePath.empty())
		{
			StopBackgroundMusic();
			return;
		}

		if (_currentBackgroundMusicPath == relativePath && _activeBackgroundMusicInstance != nullptr && !_activeBackgroundMusicInstance->IsDisposed && _activeBackgroundMusicInstance->State == SoundState::Playing)
		{
			return;
		}

		auto requestId = Interlocked::Increment(_backgroundMusicRequestId);
		StopBackgroundMusicInstance();

		_ = PlayBackgroundMusicAsync(relativePath, requestId);
	}

	void SoundController::PreloadBackgroundMusic(const std::wstring &relativePath)
	{
		if ((!Constants::BACKGROUND_MUSIC && !Constants::SOUND_EFFECTS) || relativePath.empty())
		{
			return;
		}

		_ = LoadSoundEffectDataAsync(FileSystem::combine(Constants::DataPath, relativePath));
	}

	void SoundController::StopAmbientSound()
	{
		_activeAmbientSoundInstance == nullptr ? nullptr : _activeAmbientSoundInstance->Stop(true);
		_activeAmbientSoundInstance == nullptr ? nullptr : _activeAmbientSoundInstance->Dispose();
		_activeAmbientSoundInstance = nullptr;
		_currentAmbientSoundPath = L"";
	}

	void SoundController::PlayAmbientSound(const std::wstring &relativePath)
	{
		if (!Constants::SOUND_EFFECTS || relativePath.empty())
		{
			StopAmbientSound();
			return;
		}

		if (_currentAmbientSoundPath == relativePath && _activeAmbientSoundInstance != nullptr && !_activeAmbientSoundInstance->IsDisposed && _activeAmbientSoundInstance->State == SoundState::Playing)
		{
			return;
		}

		StopAmbientSound();

		SoundEffect *ambientEffect = LoadSoundEffectData(FileSystem::combine(Constants::DataPath, relativePath));
		if (ambientEffect != nullptr)
		{
			_activeAmbientSoundInstance = ambientEffect->CreateInstance();
			_activeAmbientSoundInstance->IsLooped = true;
			_activeAmbientSoundInstance->Volume = 1.0f; // Lower volume for ambient sounds
			try
			{
				_activeAmbientSoundInstance->Play();
				_currentAmbientSoundPath = relativePath;
			}
			catch (const std::runtime_error &ex)
			{
				_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"[PlayAmbientSound] Error playing sound '{0}': {1}", relativePath, ex.what()));
				delete _activeAmbientSoundInstance;
				_activeAmbientSoundInstance = nullptr;
				_currentAmbientSoundPath = L"";
			}
		}
		else
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"[PlayAmbientSound] Failed to load SoundEffect for: {0}", relativePath));
		}
	}

	void SoundController::PreloadSound(const std::wstring &relativePath)
	{
		if ((!Constants::BACKGROUND_MUSIC && !Constants::SOUND_EFFECTS) || relativePath.empty())
		{
			return;
		}

		LoadSoundEffectData(FileSystem::combine(Constants::DataPath, relativePath));
	}

	void SoundController::PlayBufferWithAttenuation(const std::wstring &relativePath, Vector3 *sourcePosition, Vector3 *listenerPosition, float maxDistance, bool loop)
	{
		if (!Constants::SOUND_EFFECTS || relativePath.empty())
		{
			return;
		}

		std::wstring fullPath = FileSystem::combine(Constants::DataPath, relativePath);
		float distance = Vector3::Distance(sourcePosition, listenerPosition);
		float volume = 1.0f - (distance / maxDistance);
		volume = MathHelper::Clamp(volume, 0.0f, 1.0f);
		float fxFactor = Constants::SOUND_EFFECTS_VOLUME / 100.0f;

		if (loop)
		{
//C# TO C++ CONVERTER TODO TASK: There is no direct C++ equivalent to this .NET String method:
			std::wstring instanceKey = fullPath.ToLowerInvariant();
			TValue managed;
			std::unordered_map<std::wstring, ManagedLoopData*>::const_iterator _managedLoopingInstances_iterator = _managedLoopingInstances.find(instanceKey);
			if (_managedLoopingInstances_iterator == _managedLoopingInstances.end() || managed->Instance == nullptr || managed::Instance->IsDisposed)
			{
				managed = _managedLoopingInstances_iterator->second;
				SoundEffect *sfxData = LoadSoundEffectData(fullPath);
				if (sfxData == nullptr || sfxData->IsDisposed)
				{
					_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"[ManagedLoop] Failed to load SoundEffect data for: {0}", relativePath));
					return;
				}

				auto newInstance = sfxData->CreateInstance();
				newInstance->IsLooped = true;
				managed = new ManagedLoopData();
				managed->Instance = newInstance;
				managed->BaseVolume = 0.0f;
				_managedLoopingInstances[instanceKey] = managed;
			}
			else
			{
				managed = _managedLoopingInstances_iterator->second;
			}

			auto instance = managed::Instance;
			managed->BaseVolume = MathHelper::Clamp(volume, 0.0f, 1.0f);
			UpdateManagedLoopVolume(managed);

			if (managed::BaseVolume > 0.01f)
			{
				if (instance->State != SoundState::Playing)
				{
					try
					{
						instance->Play();
					}
					catch (const std::runtime_error &ex)
					{
						_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"[ManagedLoop] Error playing instance of '{0}': {1}", relativePath, ex.what()));
						delete instance;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
