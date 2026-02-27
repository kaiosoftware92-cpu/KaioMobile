#include "ClientTextureData.h"
#include "TextureScript.h"

using namespace Client::Data::Texture;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Content
{

	TextureData *ClientTexture::getInfo() const
	{
		return Info;
	}

	void ClientTexture::setInfo(TextureData *value)
	{
		Info = value;
	}

	TextureScript *ClientTexture::getScript() const
	{
		return Script;
	}

	void ClientTexture::setScript(TextureScript *value)
	{
		Script = value;
	}

	Texture2D *ClientTexture::getTexture() const
	{
		return Texture;
	}

	void ClientTexture::setTexture(Texture2D *value)
	{
		Texture = value;
	}

	DateTime ClientTexture::getLastAccessUtc() const
	{
		return LastAccessUtc;
	}

	void ClientTexture::setLastAccessUtc(DateTime value)
	{
		LastAccessUtc = value;
	}
}
