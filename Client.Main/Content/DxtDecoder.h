#pragma once

#include <vector>

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Content
{
	/// <summary>
	/// Software DXT (S3TC) texture decompression for platforms that don't support it natively (e.g., Android).
	/// Supports DXT1, DXT3, and DXT5 formats.
	/// </summary>
	class DxtDecoder final
	{
		/// <summary>
		/// Decompresses DXT1 compressed texture data to RGBA8888 format.
		/// </summary>
	public:
		static std::vector<unsigned char> DecompressDXT1(std::vector<unsigned char> &data, int width, int height);

		/// <summary>
		/// Decompresses DXT3 compressed texture data to RGBA8888 format.
		/// </summary>
		static std::vector<unsigned char> DecompressDXT3(std::vector<unsigned char> &data, int width, int height);

		/// <summary>
		/// Decompresses DXT5 compressed texture data to RGBA8888 format.
		/// </summary>
		static std::vector<unsigned char> DecompressDXT5(std::vector<unsigned char> &data, int width, int height);

	private:
		static void DecompressBlockDXT1(int x, int y, std::vector<unsigned char> &data, int offset, std::vector<unsigned char> &rgba, int width);

		static void DecompressBlockDXT3(int x, int y, std::vector<unsigned char> &data, int offset, std::vector<unsigned char> &rgba, int width);

		static void DecompressBlockDXT5(int x, int y, std::vector<unsigned char> &data, int offset, std::vector<unsigned char> &rgba, int width);

		/// <summary>
		/// Unpacks RGB565 format to Color (RGBA8888).
		/// </summary>
		static Color *Unpack565(unsigned short c);

		/// <summary>
		/// Linear interpolation between two colors.
		/// </summary>
		static Color *Lerp(Color *c1, Color *c2, float amount);

		/// <summary>
		/// Sets a pixel in the RGBA output buffer.
		/// </summary>
		static void SetPixel(std::vector<unsigned char> &rgba, int x, int y, int width, Color *c);
	};
}
