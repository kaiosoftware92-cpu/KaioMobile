#include "OZBReader.h"
#include "OZB.h"
#include "../BinaryReaderExtensions.h"

namespace Client::Data::OZB
{

	OZB *OZBReader::Read(std::vector<unsigned char> &buffer)
	{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var br = new BinaryReader(new MemoryStream(buffer));
		{
			MemoryStream tempVar(buffer);
			auto br = BinaryReader(&tempVar);;
        
			auto fileType = Client::Data::BinaryReaderExtensions::ReadString(br, 3);
        
			auto version = br.ReadByte();
        
		//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
		//			return fileType switch
		//			{
		//				"BM6" => this.ReadBM6(br, version),
		//				"BM8" => this.ReadBM8(br, version),
		//				"BM\u0018" => this.ReadBM8(br, version),
		//				_ => throw new FileLoadException($"Invalid OZB file type. Expected BM6 or BM8, Received: {fileType}"),
		//			};
		}
	}

	OZB *OZBReader::ReadBM8(BinaryReader *br, unsigned char version)
	{
		// header (14 bytes)
		auto type = br->ReadInt16();
		auto size = br->ReadInt32();
		auto res1 = br->ReadInt16();
		auto res2 = br->ReadInt16();
		auto offBits = br->ReadInt32();

		// info (40 bytes)
		auto biSize = br->ReadInt32();
		auto width = br->ReadInt32();
		auto height = br->ReadInt32();
		auto planes = br->ReadInt16();
		auto bitCount = br->ReadInt16();
		auto compression = br->ReadInt32();
		auto sizeImage = br->ReadInt32();
		auto xpelsPerMeter = br->ReadInt32();
		auto ypelsPerMeter = br->ReadInt32();
		auto clrUsed = br->ReadInt32();
		auto clrImportant = br->ReadInt32();

		auto bmpHeader = br->ReadBytes(1026);

		auto backTerrainHeight = br->ReadBytes(width * height);

		return new OZB { Version = version, Width = width, Height = height, Data = backTerrainHeight->Select([&] (std::any x)
		{
			Color::FromArgb(255, x, 0, 0);
		})->ToArray() };
	}

	OZB *OZBReader::ReadBM6(BinaryReader *br, unsigned char version)
	{
		// header
		auto type = br->ReadInt16();
		auto size = br->ReadInt32();
		auto res1 = br->ReadInt16();
		auto res2 = br->ReadInt16();
		auto offBits = br->ReadInt32();

		// info
		auto biSize = br->ReadInt32();
		auto width = br->ReadInt32();
		auto height = br->ReadInt32();
		auto planes = br->ReadInt16();
		auto bitCount = br->ReadInt16();
		auto compression = br->ReadInt32();
		auto sizeImage = br->ReadInt32();
		auto xpelsPerMeter = br->ReadInt32();
		auto ypelsPerMeter = br->ReadInt32();
		auto clrUsed = br->ReadInt32();
		auto clrImportant = br->ReadInt32();

		std::vector<Color> data(width * height);

		for (auto i = 0; i < data.size(); i++)
		{
			auto b = br->ReadByte();
			auto g = br->ReadByte();
			auto r = br->ReadByte();
			data[i] = Color::FromArgb(255, r, g, b);
		}

		OZB *tempVar = new OZB();
		tempVar->setVersion(version);
		tempVar->setWidth(width);
		tempVar->setHeight(height);
		tempVar->setData(data);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was used in a 'return' or 'throw' statement.
		return tempVar;
	}
}
