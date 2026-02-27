#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Content { class TextureScript; }

using namespace Client::Data::Texture;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Content
{
	class ClientTexture
	{
	private:
		TextureData *Info;
		TextureScript *Script;
		Texture2D *Texture;
		DateTime LastAccessUtc = DateTime::UtcNow;

	public:
		TextureData *getInfo() const;
		void setInfo(TextureData *value);
		TextureScript *getScript() const;
		void setScript(TextureScript *value);
		Texture2D *getTexture() const;
		void setTexture(Texture2D *value);
		DateTime getLastAccessUtc() const;
		void setLastAccessUtc(DateTime value);
	};
}
