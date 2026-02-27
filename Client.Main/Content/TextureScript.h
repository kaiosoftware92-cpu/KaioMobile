#pragma once

namespace Client::Main::Content
{
	class TextureScript
	{
	private:
		bool Alpha = false;
		bool Bright = false;
		bool HiddenMesh = false;
		bool StreamMesh = false;
		bool NoneBlendMesh = false;
		unsigned char ShadowMesh = 0;

	public:
		bool getAlpha() const;
		void setAlpha(bool value);
		bool getBright() const;
		void setBright(bool value);
		bool getHiddenMesh() const;
		void setHiddenMesh(bool value);
		bool getStreamMesh() const;
		void setStreamMesh(bool value);
		bool getNoneBlendMesh() const;
		void setNoneBlendMesh(bool value);
		unsigned char getShadowMesh() const;
		void setShadowMesh(unsigned char value);
	};
}
