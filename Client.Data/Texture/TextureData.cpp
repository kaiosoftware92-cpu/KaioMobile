#include "TextureData.h"

namespace Client::Data::Texture
{

	int TextureData::getWidth() const
	{
		return Width;
	}

	void TextureData::setWidth(int value)
	{
		Width = value;
	}

	int TextureData::getHeight() const
	{
		return Height;
	}

	void TextureData::setHeight(int value)
	{
		Height = value;
	}

	TextureSurfaceFormat TextureData::getFormat() const
	{
		return Format;
	}

	void TextureData::setFormat(TextureSurfaceFormat value)
	{
		Format = value;
	}

	unsigned char TextureData::getComponents() const
	{
		return Components;
	}

	void TextureData::setComponents(unsigned char value)
	{
		Components = value;
	}

	bool TextureData::getIsCompressed() const
	{
		return IsCompressed;
	}

	void TextureData::setIsCompressed(bool value)
	{
		IsCompressed = value;
	}

	std::vector<unsigned char> TextureData::getData() const
	{
		return Data;
	}

	void TextureData::setData(const std::vector<unsigned char> &value)
	{
		Data = value;
	}
}
