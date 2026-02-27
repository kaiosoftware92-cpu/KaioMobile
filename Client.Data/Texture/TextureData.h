#pragma once

#include "TextureSurfaceFormat.h"
#include <vector>

namespace Client::Data::Texture
{
	class TextureData
	{
	private:
		int Width = 0;
		int Height = 0;
		TextureSurfaceFormat Format = static_cast<TextureSurfaceFormat>(0);
		unsigned char Components = 0;
		bool IsCompressed = false;
		std::vector<unsigned char> Data = [];

	public:
		int getWidth() const;
		void setWidth(int value);
		int getHeight() const;
		void setHeight(int value);
		TextureSurfaceFormat getFormat() const;
		void setFormat(TextureSurfaceFormat value);
		unsigned char getComponents() const;
		void setComponents(unsigned char value);
		bool getIsCompressed() const;
		void setIsCompressed(bool value);
		std::vector<unsigned char> getData() const;
		void setData(const std::vector<unsigned char> &value);
	};
}
