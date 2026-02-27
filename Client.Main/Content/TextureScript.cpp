#include "TextureScript.h"

namespace Client::Main::Content
{

	bool TextureScript::getAlpha() const
	{
		return Alpha;
	}

	void TextureScript::setAlpha(bool value)
	{
		Alpha = value;
	}

	bool TextureScript::getBright() const
	{
		return Bright;
	}

	void TextureScript::setBright(bool value)
	{
		Bright = value;
	}

	bool TextureScript::getHiddenMesh() const
	{
		return HiddenMesh;
	}

	void TextureScript::setHiddenMesh(bool value)
	{
		HiddenMesh = value;
	}

	bool TextureScript::getStreamMesh() const
	{
		return StreamMesh;
	}

	void TextureScript::setStreamMesh(bool value)
	{
		StreamMesh = value;
	}

	bool TextureScript::getNoneBlendMesh() const
	{
		return NoneBlendMesh;
	}

	void TextureScript::setNoneBlendMesh(bool value)
	{
		NoneBlendMesh = value;
	}

	unsigned char TextureScript::getShadowMesh() const
	{
		return ShadowMesh;
	}

	void TextureScript::setShadowMesh(unsigned char value)
	{
		ShadowMesh = value;
	}
}
