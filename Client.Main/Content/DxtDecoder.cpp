//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DxtDecoder.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Content
{

	std::vector<unsigned char> DxtDecoder::DecompressDXT1(std::vector<unsigned char> &data, int width, int height)
	{
		std::vector<unsigned char> rgba(width * height * 4);
		int offset = 0;

		for (int y = 0; y < height; y += 4)
		{
			for (int x = 0; x < width; x += 4)
			{
				DecompressBlockDXT1(x, y, data, offset, rgba, width);
				offset += 8; // DXT1 block is 8 bytes
			}
		}
		return rgba;
	}

	std::vector<unsigned char> DxtDecoder::DecompressDXT3(std::vector<unsigned char> &data, int width, int height)
	{
		std::vector<unsigned char> rgba(width * height * 4);
		int offset = 0;

		for (int y = 0; y < height; y += 4)
		{
			for (int x = 0; x < width; x += 4)
			{
				DecompressBlockDXT3(x, y, data, offset, rgba, width);
				offset += 16; // DXT3 block is 16 bytes (8 alpha + 8 color)
			}
		}
		return rgba;
	}

	std::vector<unsigned char> DxtDecoder::DecompressDXT5(std::vector<unsigned char> &data, int width, int height)
	{
		std::vector<unsigned char> rgba(width * height * 4);
		int offset = 0;

		for (int y = 0; y < height; y += 4)
		{
			for (int x = 0; x < width; x += 4)
			{
				DecompressBlockDXT5(x, y, data, offset, rgba, width);
				offset += 16; // DXT5 block is 16 bytes (8 alpha + 8 color)
			}
		}
		return rgba;
	}

	void DxtDecoder::DecompressBlockDXT1(int x, int y, std::vector<unsigned char> &data, int offset, std::vector<unsigned char> &rgba, int width)
	{
		unsigned short c0 = BitConverter::ToUInt16(data, offset);
		unsigned short c1 = BitConverter::ToUInt16(data, offset + 2);
		unsigned int lookup = BitConverter::ToUInt32(data, offset + 4);

		std::vector<Color*> colors(4);
		colors[0] = Unpack565(c0);
		colors[1] = Unpack565(c1);

		if (c0 > c1)
		{
			colors[2] = Lerp(colors[0], colors[1], 1.0f / 3.0f);
			colors[3] = Lerp(colors[0], colors[1], 2.0f / 3.0f);
		}
		else
		{
			colors[2] = Lerp(colors[0], colors[1], 0.5f);
			colors[3] = new Color(0, 0, 0, 0); // Transparent
		}

		for (int by = 0; by < 4; by++)
		{
			for (int bx = 0; bx < 4; bx++)
			{
				int code = static_cast<int>(lookup & 3);
				lookup >>= 2;

				Color *final_Keyword = colors[code];
				SetPixel(rgba, x + bx, y + by, width, final_Keyword);
			}
		}
	}

	void DxtDecoder::DecompressBlockDXT3(int x, int y, std::vector<unsigned char> &data, int offset, std::vector<unsigned char> &rgba, int width)
	{
		// Alpha block (8 bytes) - 4-bit alpha per pixel
		unsigned long long alphaData = BitConverter::ToUInt64(data, offset);

		// Color block starts after 8 bytes of alpha
		int colorOffset = offset + 8;
		unsigned short c0 = BitConverter::ToUInt16(data, colorOffset);
		unsigned short c1 = BitConverter::ToUInt16(data, colorOffset + 2);
		unsigned int lookup = BitConverter::ToUInt32(data, colorOffset + 4);

		std::vector<Color*> colors(4);
		colors[0] = Unpack565(c0);
		colors[1] = Unpack565(c1);
		colors[2] = Lerp(colors[0], colors[1], 1.0f / 3.0f);
		colors[3] = Lerp(colors[0], colors[1], 2.0f / 3.0f);

		for (int by = 0; by < 4; by++)
		{
			for (int bx = 0; bx < 4; bx++)
			{
				int code = static_cast<int>(lookup & 3);
				lookup >>= 2;

				// Extract 4-bit alpha
				int alphaIndex = (by * 4) + bx;
				int alpha4 = static_cast<int>((alphaData >> (alphaIndex * 4)) & 0xF);
				int alpha8 = (alpha4 << 4) | alpha4; // Expand to 8-bit

				Color *final_Keyword = colors[code];
				final_Keyword->A = static_cast<unsigned char>(alpha8);

				SetPixel(rgba, x + bx, y + by, width, final_Keyword);
			}
		}
	}

	void DxtDecoder::DecompressBlockDXT5(int x, int y, std::vector<unsigned char> &data, int offset, std::vector<unsigned char> &rgba, int width)
	{
		// Alpha block (8 bytes) - interpolated alpha
		unsigned char a0 = data[offset];
		unsigned char a1 = data[offset + 1];
		unsigned long long alphaLookup = BitConverter::ToUInt64(data, offset) >> 16; // Skip a0, a1

		std::vector<float> alphas(8);
		alphas[0] = a0;
		alphas[1] = a1;

		if (a0 > a1)
		{
			for (int i = 2; i < 8; i++)
			{
				alphas[i] = ((8 - i) * a0 + (i - 1) * a1) / 7.0f;
			}
		}
		else
		{
			for (int i = 2; i < 6; i++)
			{
				alphas[i] = ((6 - i) * a0 + (i - 1) * a1) / 5.0f;
			}
			alphas[6] = 0;
			alphas[7] = 255;
		}

		// Color block starts after 8 bytes of alpha
		int colorOffset = offset + 8;
		unsigned short c0 = BitConverter::ToUInt16(data, colorOffset);
		unsigned short c1 = BitConverter::ToUInt16(data, colorOffset + 2);
		unsigned int colorLookup = BitConverter::ToUInt32(data, colorOffset + 4);

		std::vector<Color*> colors(4);
		colors[0] = Unpack565(c0);
		colors[1] = Unpack565(c1);
		colors[2] = Lerp(colors[0], colors[1], 1.0f / 3.0f);
		colors[3] = Lerp(colors[0], colors[1], 2.0f / 3.0f);

		for (int by = 0; by < 4; by++)
		{
			for (int bx = 0; bx < 4; bx++)
			{
				int alphaCode = static_cast<int>(alphaLookup & 7);
				alphaLookup >>= 3;

				int colorCode = static_cast<int>(colorLookup & 3);
				colorLookup >>= 2;

				Color *final_Keyword = colors[colorCode];
				final_Keyword->A = static_cast<unsigned char>(alphas[alphaCode]);

				SetPixel(rgba, x + bx, y + by, width, final_Keyword);
			}
		}
	}

	Color *DxtDecoder::Unpack565(unsigned short c)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
