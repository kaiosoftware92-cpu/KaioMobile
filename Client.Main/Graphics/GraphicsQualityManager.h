#pragma once

#include <string>
#include <any>
#include <optional>
#include "stringhelper.h"

using namespace Client::Main::Configuration;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Graphics
{
	enum class GraphicsQualityPreset
	{
		Auto,
		Low,
		Medium,
		High
	};

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: public readonly struct GraphicsAdapterInfo
	class GraphicsAdapterInfo
	{
	private:
		std::wstring Description;
		std::wstring DeviceName;
		std::optional<int> VendorId;
		std::optional<int> DeviceId;
		bool IsIntegrated = false;
		bool IsDiscrete = false;
		bool IsSoftware = false;

	public:
		std::wstring getDescription() const;
		std::wstring getDeviceName() const;
		std::optional<int> getVendorId() const;
		std::optional<int> getDeviceId() const;
		bool getIsIntegrated() const;
		bool getIsDiscrete() const;
		bool getIsSoftware() const;

		GraphicsAdapterInfo(const std::wstring &description, const std::wstring &deviceName, std::optional<int> &vendorId, std::optional<int> &deviceId, bool isIntegrated, bool isDiscrete, bool isSoftware);

		std::wstring ToString() const;

		GraphicsAdapterInfo() = default;
	};

	class GraphicsQualityManager final
	{
	private:
		static GraphicsQualityPreset UserPreset;
		static GraphicsQualityPreset ActivePreset;
		static GraphicsAdapterInfo LastAdapterInfo;

	public:
		static GraphicsQualityPreset getUserPreset();
		static void setUserPreset(GraphicsQualityPreset value);
		static GraphicsQualityPreset getActivePreset();
		static void setActivePreset(GraphicsQualityPreset value);
		static GraphicsAdapterInfo getLastAdapterInfo();
		static void setLastAdapterInfo(GraphicsAdapterInfo value);

		static GraphicsQualityPreset ParsePreset(const std::wstring &value);

		static void ApplyFromSettings(GraphicsSettings *settings, GraphicsAdapter *adapter, ILogger *logger);

		static void ApplyPreset(GraphicsQualityPreset preset, GraphicsAdapter *adapter, ILogger *logger);

	private:
		static GraphicsQualityPreset ResolvePreset(GraphicsQualityPreset preset, GraphicsAdapter *adapter);

		static void ApplyProfile(GraphicsQualityPreset preset);

		static GraphicsAdapterInfo GetAdapterInfo(GraphicsAdapter *adapter);

		static std::optional<int> TryGetAdapterInt(GraphicsAdapter *adapter, const std::wstring &propertyName);

		static std::wstring TryGetAdapterString(GraphicsAdapter *adapter, const std::wstring &propertyName);
	};
}
