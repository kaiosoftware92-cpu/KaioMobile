#pragma once

#include "../BaseReader.h"
#include <vector>
#include <stdexcept>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::CAP { class CameraAnglePosition; }

using namespace Delizious::Ini;

namespace Client::Data::CAP
{
	class CAPReader : public BaseReader<CameraAnglePosition*>
	{
	private:
		static CultureInfo *const InvariantCulture;

		static SectionName *const CameraAngleSection;
		static SectionName *const HeroPositionSection;
		static SectionName *const CameraPositionSection;
		static SectionName *const CameraDistanceSection;
		static SectionName *const CameraRatioSection;
		static SectionName *const CameraFOVSection;

		static PropertyKey *const AngleXKey;
		static PropertyKey *const AngleYKey;
		static PropertyKey *const AngleZKey;
		static PropertyKey *const PositionXKey;
		static PropertyKey *const PositionYKey;
		static PropertyKey *const PositionZKey;
		static PropertyKey *const DistanceKey;
		static PropertyKey *const ZDistanceKey;
		static PropertyKey *const RatioKey;
		static PropertyKey *const FOVKey;

	protected:
		CameraAnglePosition *Read(std::vector<unsigned char> &buffer) override;
	};
}
