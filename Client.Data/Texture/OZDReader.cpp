#include "OZDReader.h"
#include "TextureData.h"
#include "../BinaryReaderExtensions.h"

namespace Client::Data::Texture
{

	bool OZDReader::DecoderSettings::getUseParallel() const
	{
		return UseParallel;
	}

	void OZDReader::DecoderSettings::setUseParallel(bool value)
	{
		UseParallel = value;
	}

	OZDReader::OZDReader()
	{
	}

	TextureData *OZDReader::Read(std::vector<unsigned char> &buffer)
	{
		buffer = ModulusCryptor::ModulusCryptor::Decrypt(buffer);
		if (buffer[0] == L'D' && buffer[1] == L'D' && buffer[2] == L'S' && buffer[3] == L' ')
		{
			return ReadDDS(buffer);
		}

		throw ApplicationException(std::wstring::Format(L"Invalid OZD file"));
	}

	TextureData *OZDReader::ReadDDS(std::vector<unsigned char> &buffer)
	{
		auto header = buffer.AsSpan(0, 128);
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var br = new BinaryReader(new MemoryStream(header.ToArray()));
		{
			MemoryStream tempVar(header->ToArray());
			auto br = BinaryReader(&tempVar);;
        
			auto signature = Client::Data::BinaryReaderExtensions::ReadString(br, 4);
			auto headerSize = br.ReadInt32();
			auto flags = br.ReadInt32();
			auto height = br.ReadInt32();
			auto width = br.ReadInt32();
			auto pitchOrLinearSize = br.ReadInt32();
			auto depth = br.ReadInt32();
			auto mipMapCount = br.ReadInt32();
        
			br.BaseStream->Seek(84, SeekOrigin::Begin);
			auto pixelFormat = Client::Data::BinaryReaderExtensions::ReadString(br, 4);
        
		//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
		//			TextureSurfaceFormat surfaceFormat = pixelFormat switch
		//			{
		//				"DXT1" => TextureSurfaceFormat.Dxt1,
		//				"DXT3" => TextureSurfaceFormat.Dxt3,
		//				"DXT5" => TextureSurfaceFormat.Dxt5,
		//				_ => throw new ApplicationException($"Unsupported DDS format: {pixelFormat}")
		//			};
        
			auto compressedData = buffer.AsSpan(128)->ToArray();
        
			TextureData *tempVar2 = new TextureData();
			tempVar2->setWidth(width);
			tempVar2->setHeight(height);
			tempVar2->setFormat(surfaceFormat);
			tempVar2->setIsCompressed(true);
			tempVar2->setData(compressedData);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was used in a 'return' or 'throw' statement.
			return tempVar2;
		}
	}
}
