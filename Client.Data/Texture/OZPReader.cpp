#include "OZPReader.h"
#include "TextureData.h"
#include "TextureSurfaceFormat.h"

using namespace SixLabors::ImageSharp::PixelFormats;
using namespace SixLabors::ImageSharp;

namespace Client::Data::Texture
{

	TextureData *OZPReader::Read(std::vector<unsigned char> &buffer)
	{
		if (buffer[0] == 137 && buffer[1] == L'P' && buffer[2] == L'N' && buffer[3] == L'G')
		{
			return this->ReadPNG(buffer[4..]);
		}

		throw ApplicationException(std::wstring::Format(L"Invalid file format"));
	}

	TextureData *OZPReader::ReadPNG(std::vector<unsigned char> &buffer)
	{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var image = Image.Load<Rgba32>(buffer);
		{
			auto image = Image->Load<Rgba32*>(buffer);;
        
			int width = image.Width;
			int height = image.Height;
        
			auto data = std::vector<unsigned char>(width * height * 4);
			image.CopyPixelDataTo(data);
        
			TextureData *tempVar = new TextureData();
			tempVar->setWidth(width);
			tempVar->setHeight(height);
			tempVar->setComponents(4);
			tempVar->setData(data);
			tempVar->setIsCompressed(false);
			tempVar->setFormat(TextureSurfaceFormat::Color);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was used in a 'return' or 'throw' statement.
			return tempVar;
		}
	}
}
