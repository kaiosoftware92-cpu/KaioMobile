//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MuOnlineSettings.h"

using namespace Client::Main::Core::Client;

namespace Client::Main::Configuration
{

	bool PacketLoggingSettings::getShowWeather() const
	{
		return ShowWeather;
	}

	void PacketLoggingSettings::setShowWeather(bool value)
	{
		ShowWeather = value;
	}

	bool PacketLoggingSettings::getShowDamage() const
	{
		return ShowDamage;
	}

	void PacketLoggingSettings::setShowDamage(bool value)
	{
		ShowDamage = value;
	}

	bool PacketLoggingSettings::getLogPacketsHex() const
	{
		return LogPacketsHex;
	}

	void PacketLoggingSettings::setLogPacketsHex(bool value)
	{
		LogPacketsHex = value;
	}

	int PacketLoggingSettings::getLogPacketsHexMaxBytes() const
	{
		return LogPacketsHexMaxBytes;
	}

	void PacketLoggingSettings::setLogPacketsHexMaxBytes(int value)
	{
		LogPacketsHexMaxBytes = value;
	}

	int GraphicsSettings::getWidth() const
	{
		return Width;
	}

	void GraphicsSettings::setWidth(int value)
	{
		Width = value;
	}

	int GraphicsSettings::getHeight() const
	{
		return Height;
	}

	void GraphicsSettings::setHeight(int value)
	{
		Height = value;
	}

	bool GraphicsSettings::getIsFullScreen() const
	{
		return IsFullScreen;
	}

	void GraphicsSettings::setIsFullScreen(bool value)
	{
		IsFullScreen = value;
	}

	int GraphicsSettings::getUiVirtualWidth() const
	{
		return UiVirtualWidth;
	}

	void GraphicsSettings::setUiVirtualWidth(int value)
	{
		UiVirtualWidth = value;
	}

	int GraphicsSettings::getUiVirtualHeight() const
	{
		return UiVirtualHeight;
	}

	void GraphicsSettings::setUiVirtualHeight(int value)
	{
		UiVirtualHeight = value;
	}

	std::wstring GraphicsSettings::getQualityPreset() const
	{
		return QualityPreset;
	}

	void GraphicsSettings::setQualityPreset(const std::wstring &value)
	{
		QualityPreset = value;
	}

	bool LeafEffectSettingsBase::getEnabled() const
	{
		return Enabled;
	}

	void LeafEffectSettingsBase::setEnabled(bool value)
	{
		Enabled = value;
	}

	std::wstring LeafEffectSettingsBase::getTexturePath() const
	{
		return TexturePath;
	}

	void LeafEffectSettingsBase::setTexturePath(const std::wstring &value)
	{
		TexturePath = value;
	}

	std::vector<std::wstring> LeafEffectSettingsBase::getTexturePaths() const
	{
		return TexturePaths;
	}

	void LeafEffectSettingsBase::setTexturePaths(const std::vector<std::wstring> &value)
	{
		TexturePaths = value;
	}

	int LeafEffectSettingsBase::getMaxParticles() const
	{
		return MaxParticles;
	}

	void LeafEffectSettingsBase::setMaxParticles(int value)
	{
		MaxParticles = value;
	}

	float LeafEffectSettingsBase::getSpawnRate() const
	{
		return SpawnRate;
	}

	void LeafEffectSettingsBase::setSpawnRate(float value)
	{
		SpawnRate = value;
	}

	float LeafEffectSettingsBase::getMinLifetime() const
	{
		return MinLifetime;
	}

	void LeafEffectSettingsBase::setMinLifetime(float value)
	{
		MinLifetime = value;
	}

	float LeafEffectSettingsBase::getMaxLifetime() const
	{
		return MaxLifetime;
	}

	void LeafEffectSettingsBase::setMaxLifetime(float value)
	{
		MaxLifetime = value;
	}

	float LeafEffectSettingsBase::getFadeInDuration() const
	{
		return FadeInDuration;
	}

	void LeafEffectSettingsBase::setFadeInDuration(float value)
	{
		FadeInDuration = value;
	}

	float LeafEffectSettingsBase::getFadeOutDuration() const
	{
		return FadeOutDuration;
	}

	void LeafEffectSettingsBase::setFadeOutDuration(float value)
	{
		FadeOutDuration = value;
	}

	float LeafEffectSettingsBase::getMinHorizontalSpeed() const
	{
		return MinHorizontalSpeed;
	}

	void LeafEffectSettingsBase::setMinHorizontalSpeed(float value)
	{
		MinHorizontalSpeed = value;
	}

	float LeafEffectSettingsBase::getMaxHorizontalSpeed() const
	{
		return MaxHorizontalSpeed;
	}

	void LeafEffectSettingsBase::setMaxHorizontalSpeed(float value)
	{
		MaxHorizontalSpeed = value;
	}

	float LeafEffectSettingsBase::getVerticalSpeedRange() const
	{
		return VerticalSpeedRange;
	}

	void LeafEffectSettingsBase::setVerticalSpeedRange(float value)
	{
		VerticalSpeedRange = value;
	}

	float LeafEffectSettingsBase::getDriftStrength() const
	{
		return DriftStrength;
	}

	void LeafEffectSettingsBase::setDriftStrength(float value)
	{
		DriftStrength = value;
	}

	float LeafEffectSettingsBase::getMaxDistance() const
	{
		return MaxDistance;
	}

	void LeafEffectSettingsBase::setMaxDistance(float value)
	{
		MaxDistance = value;
	}

	float LeafEffectSettingsBase::getBaseScale() const
	{
		return BaseScale;
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
