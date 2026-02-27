#pragma once

#include "../BaseReader.h"
#include <string>
#include <vector>
#include <cmath>
#include "exceptionhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::Texture { class TextureData; }

namespace Client::Data::Texture
{
	class OZTReader : public BaseReader<TextureData*>
	{
	public:
		static constexpr int MAX_WIDTH = 1024;
		static constexpr int MAX_HEIGHT = 1024;
	private:
		static constexpr int HEADER_SIZE = 16;
		static const std::wstring INVALID_OZT_MESSAGE;
		static constexpr int COMPONENTS = 4;

	protected:
		TextureData *Read(std::vector<unsigned char> &buffer) override;

	private:
		static int GetNearestPowerOfTwo(int value);
	};
}
