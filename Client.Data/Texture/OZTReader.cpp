#include "OZTReader.h"
#include "TextureData.h"
#include "TextureSurfaceFormat.h"

namespace Client::Data::Texture
{

const std::wstring OZTReader::INVALID_OZT_MESSAGE = L"Invalid OZT file";

	TextureData *OZTReader::Read(std::vector<unsigned char> &buffer)
	{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var br = new BinaryReader(new MemoryStream(buffer));
		{
			MemoryStream tempVar(buffer);
			auto br = BinaryReader(&tempVar);;
			br.BaseStream->Seek(HEADER_SIZE, SeekOrigin::Begin);
        
			short nx = br.ReadInt16();
			short ny = br.ReadInt16();
			unsigned char depth = br.ReadByte();
			unsigned char u1 = br.ReadByte();
			if (depth != 32 || nx > MAX_WIDTH || ny > MAX_HEIGHT)
			{
				throw FileLoadException(INVALID_OZT_MESSAGE);
			}
        
			int width = GetNearestPowerOfTwo(nx);
			int height = GetNearestPowerOfTwo(ny);
			auto data = std::vector<unsigned char>(width * height * COMPONENTS);
        
			for (int y = 0; y < ny; y++)
			{
				int dstIndex = (ny - 1 - y) * width * COMPONENTS;
				for (int x = 0; x < nx; x++)
				{
					data[dstIndex + 2] = br.ReadByte(); // Red
					data[dstIndex + 1] = br.ReadByte(); // Green
					data[dstIndex + 0] = br.ReadByte(); // Blue
					data[dstIndex + 3] = br.ReadByte(); // Alpha
					dstIndex += COMPONENTS;
				}
			}
        
			TextureData *tempVar2 = new TextureData();
			tempVar2->setWidth(width);
			tempVar2->setHeight(height);
			tempVar2->setComponents(COMPONENTS);
			tempVar2->setData(data);
			tempVar2->setIsCompressed(false);
			tempVar2->setFormat(TextureSurfaceFormat::Color);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was used in a 'return' or 'throw' statement.
			return tempVar2;
		}
	}

	int OZTReader::GetNearestPowerOfTwo(int value)
	{
		return static_cast<int>(std::pow(2, std::ceil(Math::Log(value, 2))));
	}
}
