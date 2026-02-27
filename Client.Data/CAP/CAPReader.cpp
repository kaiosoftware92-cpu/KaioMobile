#include "CAPReader.h"
#include "CameraAnglePosition.h"
#include "../FileCryptor.h"

using namespace Delizious::Ini;

namespace Client::Data::CAP
{

CultureInfo *const CAPReader::InvariantCulture = CultureInfo::InvariantCulture;
SectionName *const CAPReader::CameraAngleSection = SectionName->Create(L"CAMERA ANGLE");
SectionName *const CAPReader::HeroPositionSection = SectionName->Create(L"HERO POSITION");
SectionName *const CAPReader::CameraPositionSection = SectionName->Create(L"CAMERA POSITION");
SectionName *const CAPReader::CameraDistanceSection = SectionName->Create(L"CAMERA DISTANCE");
SectionName *const CAPReader::CameraRatioSection = SectionName->Create(L"CAMERA RATIO");
SectionName *const CAPReader::CameraFOVSection = SectionName->Create(L"CAMERA FOV");
PropertyKey *const CAPReader::AngleXKey = PropertyKey::Create(L"Angle X");
PropertyKey *const CAPReader::AngleYKey = PropertyKey::Create(L"Angle Y");
PropertyKey *const CAPReader::AngleZKey = PropertyKey::Create(L"Angle Z");
PropertyKey *const CAPReader::PositionXKey = PropertyKey::Create(L"Position X");
PropertyKey *const CAPReader::PositionYKey = PropertyKey::Create(L"Position Y");
PropertyKey *const CAPReader::PositionZKey = PropertyKey::Create(L"Position Z");
PropertyKey *const CAPReader::DistanceKey = PropertyKey::Create(L"Distance");
PropertyKey *const CAPReader::ZDistanceKey = PropertyKey::Create(L"Z_Distance");
PropertyKey *const CAPReader::RatioKey = PropertyKey::Create(L"Ratio");
PropertyKey *const CAPReader::FOVKey = PropertyKey::Create(L"FOV");

	CameraAnglePosition *CAPReader::Read(std::vector<unsigned char> &buffer)
	{
		try
		{
			buffer = (buffer.size() > 4 && buffer[0] == L'M' && buffer[1] == L'A' && buffer[2] == L'P' && buffer[3] == 1) ? ModulusCryptor::ModulusCryptor::Decrypt(buffer.AsSpan(4)->ToArray()) : FileCryptor::Decrypt(buffer);

			auto content = Encoding::UTF8->GetString(buffer);

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var reader = new StringReader(content);
			{
				auto reader = StringReader(content);;
				auto document = IniDocument::LoadFrom(reader, IniDocumentConfiguration::Default);
        
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				float GetFloat(SectionName section, PropertyKey key)
	//					{
	//						var property = document.ReadProperty(section, key);
	//						if (property == nullptr)
	//						{
	//							throw new InvalidDataException(string.Format("Property '{0}' not found in section '{1}'.", key, section));
	//						}
	//	
	//						if (float.TryParse(property.ToString(), InvariantCulture, out float result))
	//						{
	//							return result;
	//						}
	//						else
	//						{
	//							throw new FormatException(string.Format("Property '{0}' in section '{1}' is not a valid float.", key, section));
	//						}
	//					}
        
				CameraAnglePosition *tempVar = new CameraAnglePosition();
				tempVar->setCameraAngle(Vector3(GetFloat(CameraAngleSection, AngleXKey), GetFloat(CameraAngleSection, AngleYKey), GetFloat(CameraAngleSection, AngleZKey)));
				tempVar->setHeroPosition(Vector3(GetFloat(HeroPositionSection, PositionXKey), GetFloat(HeroPositionSection, PositionYKey), GetFloat(HeroPositionSection, PositionZKey)));
				tempVar->setCameraPosition(Vector3(GetFloat(CameraPositionSection, PositionXKey), GetFloat(CameraPositionSection, PositionYKey), GetFloat(CameraPositionSection, PositionZKey)));
				tempVar->setCameraDistance(GetFloat(CameraDistanceSection, DistanceKey));
				tempVar->setCameraZDistance(GetFloat(CameraDistanceSection, ZDistanceKey));
				tempVar->setCameraRatio(GetFloat(CameraRatioSection, RatioKey));
				tempVar->setCameraFOV(GetFloat(CameraFOVSection, FOVKey));

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was used in a 'return' or 'throw' statement.
				return tempVar;
			}
		}
		catch (const std::runtime_error &ex)
		{
			throw InvalidOperationException("Failed to read CameraAnglePosition data.", ex);
		}
	}
}
