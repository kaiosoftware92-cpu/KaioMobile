#pragma once

#include "../BaseReader.h"
#include <string>
#include <vector>
#include "exceptionhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::Texture { class TextureData; }

namespace Client::Data::Texture
{
	class OZDReader : public BaseReader<TextureData*>
	{
	public:
		class DecoderSettings
		{
		private:
			bool UseParallel = false;

		public:
			bool getUseParallel() const;
			void setUseParallel(bool value);
		};

	public:
		OZDReader();

	protected:
		TextureData *Read(std::vector<unsigned char> &buffer) override;

	private:
		TextureData *ReadDDS(std::vector<unsigned char> &buffer);
	};
}
