#pragma once

#include "../BaseReader.h"
#include <string>
#include <vector>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::Texture { class TextureData; }

using namespace SixLabors::ImageSharp;
using namespace SixLabors::ImageSharp::PixelFormats;

namespace Client::Data::Texture
{
	class OZJReader : public BaseReader<TextureData*>
	{
	public:
		static constexpr int MAX_WIDTH = 1024;
		static constexpr int MAX_HEIGHT = 1024;

	protected:
		TextureData *Read(std::vector<unsigned char> &buffer) override;
	};
}
