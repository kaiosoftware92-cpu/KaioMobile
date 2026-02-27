#include "OZJReader.h"
#include "TextureData.h"
#include "TextureSurfaceFormat.h"

using namespace SixLabors::ImageSharp;
using namespace SixLabors::ImageSharp::PixelFormats;

namespace Client::Data::Texture
{

	TextureData *OZJReader::Read(std::vector<unsigned char> &buffer)
	{
		// Carregar o buffer sem necessidade de conversão adicional para array
		auto spanBuffer = buffer.AsSpan();

		// Ler informações diretamente do buffer
		unsigned int magicNumber = BitConverter::ToUInt32(spanBuffer->Slice(0, 4));
		short version = BitConverter::ToInt16(spanBuffer->Slice(4, 2));
		std::wstring format = Encoding::ASCII->GetString(spanBuffer->Slice(6, 4));

		bool isTopDownSort = BitConverter::ToBoolean(spanBuffer->Slice(17, 1));

		// Extrair dados JPEG a partir do buffer
		auto jpgBuffer = spanBuffer->Slice(24);

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var image = Image.Load<Rgb24>(jpgBuffer);
		{
			auto image = Image->Load<Rgb24*>(jpgBuffer);;
			int jpegWidth = image.Width;
			int jpegHeight = image.Height;
        
			if (jpegWidth > MAX_WIDTH || jpegHeight > MAX_HEIGHT)
			{
				throw FileLoadException(StringHelper::formatSimple(L"Invalid OZJ Dimensions: Width={0}, Height={1}", jpegWidth, jpegHeight));
			}
        
			// Copiar dados de imagem
			auto data = std::vector<unsigned char>(jpegWidth * jpegHeight * 3);
			image.CopyPixelDataTo(data);
        
			// Verificar necessidade de ordenação top-down
			if (!isTopDownSort)
			{
				int rowSize = jpegWidth * 3;
				for (int y = 0; y < jpegHeight; y++)
				{
					int topIndex = y * rowSize;
					int bottomIndex = (jpegHeight - y - 1) * rowSize;
        
					for (int i = 0; i < rowSize; i++)
					{
						unsigned char temp = data[topIndex + i];
						data[topIndex + i] = data[bottomIndex + i];
						data[bottomIndex + i] = temp;
					}
				}
			}
        
			TextureData *tempVar = new TextureData();
			tempVar->setWidth(jpegWidth);
			tempVar->setHeight(jpegHeight);
			tempVar->setComponents(3);
			tempVar->setData(data);
			tempVar->setIsCompressed(false);
			tempVar->setFormat(TextureSurfaceFormat::Color);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was used in a 'return' or 'throw' statement.
			return tempVar;
		}
	}
}
