//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "GraphicsQualityManager.h"
#include "../Constants.h"

using namespace Client::Main::Configuration;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Graphics
{

	std::wstring GraphicsAdapterInfo::getDescription() const
	{
		return Description;
	}

	std::wstring GraphicsAdapterInfo::getDeviceName() const
	{
		return DeviceName;
	}

	std::optional<int> GraphicsAdapterInfo::getVendorId() const
	{
		return VendorId;
	}

	std::optional<int> GraphicsAdapterInfo::getDeviceId() const
	{
		return DeviceId;
	}

	bool GraphicsAdapterInfo::getIsIntegrated() const
	{
		return IsIntegrated;
	}

	bool GraphicsAdapterInfo::getIsDiscrete() const
	{
		return IsDiscrete;
	}

	bool GraphicsAdapterInfo::getIsSoftware() const
	{
		return IsSoftware;
	}

	GraphicsAdapterInfo::GraphicsAdapterInfo(const std::wstring &description, const std::wstring &deviceName, std::optional<int> &vendorId, std::optional<int> &deviceId, bool isIntegrated, bool isDiscrete, bool isSoftware)
	{
		Description = (description != nullptr) ? description : L"";
		DeviceName = (deviceName != nullptr) ? deviceName : L"";
		VendorId = vendorId;
		DeviceId = deviceId;
		IsIntegrated = isIntegrated;
		IsDiscrete = isDiscrete;
		IsSoftware = isSoftware;
	}

	std::wstring GraphicsAdapterInfo::ToString() const
	{
		std::wstring vendor = getVendorId() ? std::wstring::Format(L"0x{0:X4}", getVendorId().value()) : L"unknown";
		return std::wstring::Format(L"{0} ({1}) Vendor={2}, Integrated={3}, Discrete={4}, Software={5}", getDescription(), getDeviceName(), vendor, getIsIntegrated(), getIsDiscrete(), getIsSoftware());
	}

GraphicsQualityPreset GraphicsQualityManager::UserPreset = GraphicsQualityPreset::Auto;
GraphicsQualityPreset GraphicsQualityManager::ActivePreset = GraphicsQualityPreset::High;
GraphicsAdapterInfo GraphicsQualityManager::LastAdapterInfo = GraphicsAdapterInfo(L"", L"", std::nullopt, std::nullopt, false, false, false);

	GraphicsQualityPreset GraphicsQualityManager::getUserPreset()
	{
		return UserPreset;
	}

	void GraphicsQualityManager::setUserPreset(GraphicsQualityPreset value)
	{
		UserPreset = value;
	}

	GraphicsQualityPreset GraphicsQualityManager::getActivePreset()
	{
		return ActivePreset;
	}

	void GraphicsQualityManager::setActivePreset(GraphicsQualityPreset value)
	{
		ActivePreset = value;
	}

	GraphicsAdapterInfo GraphicsQualityManager::getLastAdapterInfo()
	{
		return LastAdapterInfo;
	}

	void GraphicsQualityManager::setLastAdapterInfo(GraphicsAdapterInfo value)
	{
		LastAdapterInfo = value;
	}

	GraphicsQualityPreset GraphicsQualityManager::ParsePreset(const std::wstring &value)
	{
		if (StringHelper::isEmptyOrWhiteSpace(value))
		{
			return GraphicsQualityPreset::Auto;
		}

		GraphicsQualityPreset preset;
		if (Enum::TryParse(value, true, preset))
		{
			return preset;
		}

		return GraphicsQualityPreset::Auto;
	}

	void GraphicsQualityManager::ApplyFromSettings(GraphicsSettings *settings, GraphicsAdapter *adapter, ILogger *logger)
	{
		auto preset = ParsePreset(settings == nullptr ? L"": settings->getQualityPreset());
		ApplyPreset(preset, adapter, logger);
	}

	void GraphicsQualityManager::ApplyPreset(GraphicsQualityPreset preset, GraphicsAdapter *adapter, ILogger *logger)
	{
		setUserPreset(preset);
		auto resolved = ResolvePreset(preset, adapter);
		setActivePreset(resolved);
		ApplyProfile(resolved);

		if (logger != nullptr)
		{
			if (preset == GraphicsQualityPreset::Auto)
			{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
				logger->LogInformation(L"Graphics preset: {UserPreset} -> {ResolvedPreset}. Adapter: {Adapter}", preset, resolved, getLastAdapterInfo().ToString());
			}
			else
			{
				logger->LogInformation(L"Graphics preset: {UserPreset} applied.", preset);
			}
		}
	}

	GraphicsQualityPreset GraphicsQualityManager::ResolvePreset(GraphicsQualityPreset preset, GraphicsAdapter *adapter)
	{
		if (preset != GraphicsQualityPreset::Auto)
		{
			return preset;
		}

		if (OperatingSystem::IsAndroid())
		{
			return GraphicsQualityPreset::Low;
		}

		setLastAdapterInfo(GetAdapterInfo(adapter));

		if (getLastAdapterInfo().getIsSoftware() || getLastAdapterInfo().getIsIntegrated())
		{
			return GraphicsQualityPreset::Medium;
		}

		if (getLastAdapterInfo().getIsDiscrete())
		{
			return GraphicsQualityPreset::High;
		}

		// Unknown adapters default to Medium for safety.
		return GraphicsQualityPreset::Medium;
	}

	void GraphicsQualityManager::ApplyProfile(GraphicsQualityPreset preset)
	{
		switch (preset)
		{
			case GraphicsQualityPreset::Low:
				Constants::RENDER_SCALE = 0.75f;
				Constants::MSAA_ENABLED = false;
				Constants::ENABLE_DYNAMIC_LIGHTS = false;
				Constants::ENABLE_DYNAMIC_LIGHTING_SHADER = false;
				Constants::ENABLE_TERRAIN_GPU_LIGHTING = false;
				Constants::OPTIMIZE_FOR_INTEGRATED_GPU = true;
				Constants::HIGH_QUALITY_TEXTURES = false;
				Constants::DRAW_GRASS = false;
				Constants::ENABLE_ITEM_MATERIAL_SHADER = false;
				Constants::ENABLE_MONSTER_MATERIAL_SHADER = false;
				Constants::ENABLE_WEAPON_TRAIL = false;
				Constants::DYNAMIC_LIGHT_UPDATE_FPS = 20;
				break;

			case GraphicsQualityPreset::Medium:
				Constants::RENDER_SCALE = 1.0f;
				Constants::MSAA_ENABLED = false;
				Constants::ENABLE_DYNAMIC_LIGHTS = true;
				Constants::ENABLE_DYNAMIC_LIGHTING_SHADER = true;
				Constants::ENABLE_TERRAIN_GPU_LIGHTING = false;
				Constants::OPTIMIZE_FOR_INTEGRATED_GPU = false;
				Constants::HIGH_QUALITY_TEXTURES = true;
				Constants::DRAW_GRASS = false;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
