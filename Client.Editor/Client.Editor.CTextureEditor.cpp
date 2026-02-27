//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "Client.Editor.CTextureEditor.h"

using namespace Client::Data::OZB;
using namespace Client::Data::Texture;

namespace Client::Editor
{

	TextureData *CTextureEditor::getData() const
	{
		return Data;
	}

	void CTextureEditor::setData(TextureData *value)
	{
		Data = value;
	}

	CTextureEditor::CTextureEditor()
	{
		InitializeComponent();
		pictureBox1->BackColor = Color::White;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async void Init(string filePath)
	void CTextureEditor::Init(const std::wstring &filePath)
	{
//C# TO C++ CONVERTER TODO TASK: There is no direct C++ equivalent to this .NET String method:
		auto ext = Path->GetExtension(filePath)->ToLowerInvariant();

//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//		switch (ext)
//ORIGINAL LINE: case ".ozj":
		if (ext == L".ozj")
		{
					auto reader = new OZJReader();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
					setData(await reader->Load(filePath));
					SetData();
		}
//ORIGINAL LINE: case ".ozt":
		else if (ext == L".ozt")
		{
					auto reader = new OZTReader();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
					setData(await reader->Load(filePath));
					SetData();
		}
//ORIGINAL LINE: case ".ozb":
		else if (ext == L".ozb")
		{
					auto reader = new OZBReader();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
					auto texture = await reader->Load(filePath);
					setData(new TextureData { Components = 4, Width = texture->Width, Height = texture->Height, Data = texture->Data->SelectMany([&] (std::any x)
					{
						{x::R, x::G, x::B, x::A};
					})->ToArray() });
		}
//ORIGINAL LINE: case ".ozd":
		else if (ext == L".ozd")
		{
					auto reader = new OZDReader();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
					setData(await reader->Load(filePath));
					SetData();
		}
//ORIGINAL LINE: case ".ozp":
		else if (ext == L".ozp")
		{
					auto reader = new OZPReader();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
					setData(await reader->Load(filePath));
					SetData();
		}
		else
		{
				delete reader;
				throw NotImplementedException(StringHelper::formatSimple(L"Extension {0} not supported", ext));
		}
	}

	void CTextureEditor::SetData()
	{
		auto textureData = getData();

		auto bitmap = new Bitmap(static_cast<int>(textureData->Width), static_cast<int>(textureData->Height), System::Drawing::Imaging::PixelFormat::Format32bppArgb);

		auto data = textureData->Data;
		auto components = textureData->Components;

		switch (textureData->Format)
		{
			case TextureSurfaceFormat::Color:
				// Nothing todo, already in Color format
				break;
			case TextureSurfaceFormat::Dxt3:
				data = DecompressDxt3(data, static_cast<int>(textureData->Width), static_cast<int>(textureData->Height));
				components = 4;
				break;
			default:

				delete bitmap;
				throw std::runtime_error(StringHelper::formatSimple(L"Texture format {0} not supported", textureData->Format));
		}

		for (int y = 0; y < textureData->Height; y++)
		{
			for (int x = 0; x < textureData->Width; x++)
			{
				int index = (y * static_cast<int>(textureData->Width) + x) * components;

				unsigned char r = data[index];
				unsigned char g = data[index + 1];
				unsigned char b = data[index + 2];
				unsigned char a = (components == 4) ? data[index + 3] : static_cast<unsigned char>(255); // Si son RGB, se asume A = 255

				Color *color = Color::FromArgb(a, r, g, b);

				bitmap->SetPixel(x, y, color);
			}
		}

		pictureBox1->Image = bitmap;

//C# TO C++ CONVERTER TODO TASK: A 'delete bitmap' statement was not added since bitmap was assigned to another object. Handle memory management manually.
	}

	std::vector<unsigned char> CTextureEditor::DecompressDxt3(std::vector<unsigned char> &data, int width, int height)
	{
		std::vector<unsigned char> output(width * height * 4);
		int blockIndex = 0;

		for (int y = 0; y < height; y += 4)
		{
			for (int x = 0; x < width; x += 4)
			{
				unsigned long long alphaData = BitConverter::ToUInt64(data, blockIndex);
				unsigned short color0 = BitConverter::ToUInt16(data, blockIndex + 8);
				unsigned short color1 = BitConverter::ToUInt16(data, blockIndex + 10);
				unsigned int colorIndices = BitConverter::ToUInt32(data, blockIndex + 12);

				blockIndex += 16;

				auto colors = DecodeColors(color0, color1);

				for (int py = 0; py < 4; py++)
				{
					for (int px = 0; px < 4; px++)
					{
						int pixelIndex = py * 4 + px;

						int alpha = static_cast<int>((alphaData >> (pixelIndex * 4)) & 0xF);
						alpha = (alpha << 4) | alpha; // 4 → 8 bits

						int colorIndex = static_cast<int>((colorIndices >> (pixelIndex * 2)) & 0x3);
						auto c = colors[colorIndex];

						int outX = x + px;
						int outY = y + py;

						if (outX < width && outY < height)
						{
							int outIdx = (outY * width + outX) * 4;
							output[outIdx + 0] = c->R;
							output[outIdx + 1] = c->G;
							output[outIdx + 2] = c->B;
							output[outIdx + 3] = static_cast<unsigned char>(alpha);
						}
					}
				}
			}
		}

		return output;
	}

	std::vector<Color*> CTextureEditor::DecodeColors(unsigned short c0, unsigned short c1)
	{
		std::vector<Color*> colors(4);

		colors[0] = Rgb565ToColor(c0);
		colors[1] = Rgb565ToColor(c1);

		colors[2] = Color::FromArgb((2 * colors[0]->R + colors[1]->R) / 3, (2 * colors[0]->G + colors[1]->G) / 3, (2 * colors[0]->B + colors[1]->B) / 3);

		colors[3] = Color::FromArgb((colors[0]->R + 2 * colors[1]->R) / 3, (colors[0]->G + 2 * colors[1]->G) / 3, (colors[0]->B + 2 * colors[1]->B) / 3);

		return colors;
	}

	Color *CTextureEditor::Rgb565ToColor(unsigned short value)
	{
		int r = ((value >> 11) & 0x1F) << 3;
		int g = ((value >> 5) & 0x3F) << 2;
		int b = (value & 0x1F) << 3;


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
