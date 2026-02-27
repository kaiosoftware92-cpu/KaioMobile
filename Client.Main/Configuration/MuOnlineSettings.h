#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <unordered_map>
#include <vector>

using namespace Client::Main::Core::Client;

namespace Client::Main::Configuration
{
	class PacketLoggingSettings
	{
	private:
		bool ShowWeather = true;
		bool ShowDamage = true;
		bool LogPacketsHex = false;
		int LogPacketsHexMaxBytes = 64;

	public:
		bool getShowWeather() const;
		void setShowWeather(bool value);
		bool getShowDamage() const;
		void setShowDamage(bool value);
		bool getLogPacketsHex() const;
		void setLogPacketsHex(bool value);
		int getLogPacketsHexMaxBytes() const;
		void setLogPacketsHexMaxBytes(int value);
	};

	class GraphicsSettings
	{
	private:
		int Width = 1280;
		int Height = 720;
		bool IsFullScreen = false;
		int UiVirtualWidth = 1280;
		int UiVirtualHeight = 720;
		std::wstring QualityPreset = L"Auto";

	public:
		int getWidth() const;
		void setWidth(int value);
		int getHeight() const;
		void setHeight(int value);
		bool getIsFullScreen() const;
		void setIsFullScreen(bool value);
		int getUiVirtualWidth() const;
		void setUiVirtualWidth(int value);
		int getUiVirtualHeight() const;
		void setUiVirtualHeight(int value);
		std::wstring getQualityPreset() const;
		void setQualityPreset(const std::wstring &value);
	};

	class LeafEffectSettingsBase
	{
	private:
		bool Enabled = true;
		std::wstring TexturePath = L"World1/leaf01.tga";
		std::vector<std::wstring> TexturePaths;
		int MaxParticles = 140;
		float SpawnRate = 12.0f;
		float MinLifetime = 10.0f;
		float MaxLifetime = 20.0f;
		float FadeInDuration = 0.8f;
		float FadeOutDuration = 2.0f;
		float MinHorizontalSpeed = 12.0f;
		float MaxHorizontalSpeed = 28.0f;
		float VerticalSpeedRange = 4.0f;
		float DriftStrength = 3.5f;
		float MaxDistance = 2000.0f;
		float BaseScale = 36.0f;
		float ScaleVariance = 14.0f;
		float TiltStrength = 0.45f;
		float SwayStrength = 18.0f;

	public:
		bool getEnabled() const;
		void setEnabled(bool value);
		std::wstring getTexturePath() const;
		void setTexturePath(const std::wstring &value);
		std::vector<std::wstring> getTexturePaths() const;
		void setTexturePaths(const std::vector<std::wstring> &value);
		int getMaxParticles() const;
		void setMaxParticles(int value);
		float getSpawnRate() const;
		void setSpawnRate(float value);
		float getMinLifetime() const;
		void setMinLifetime(float value);
		float getMaxLifetime() const;
		void setMaxLifetime(float value);
		float getFadeInDuration() const;
		void setFadeInDuration(float value);
		float getFadeOutDuration() const;
		void setFadeOutDuration(float value);
		float getMinHorizontalSpeed() const;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
