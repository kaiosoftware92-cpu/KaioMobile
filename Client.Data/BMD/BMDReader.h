#pragma once

#include "../BaseReader.h"
#include <string>
#include <vector>
#include <algorithm>
#include "exceptionhelper.h"
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::BMD { class BMD; }
namespace Client::Data::BMD { class BMDTextureMesh; }
namespace Client::Data::BMD { class BMDTextureAction; }
namespace Client::Data::BMD { class BMDTextureBone; }

namespace Client::Data::BMD
{
	class BMDReader : public BaseReader<BMD*>
	{
	private:
		static const std::wstring EXPECTED_FILE_TYPE;
		static constexpr int MINIMAL_BUFFER_SIZE = 8;
		static constexpr int STRING_LENGTH = 32;

		/// <summary>
		/// Public method to read BMD from byte array (for embedded resources)
		/// </summary>
	public:
		BMD *ReadFromBuffer(std::vector<unsigned char> &buffer);

	protected:
		BMD *Read(std::vector<unsigned char> &buffer) override;

	private:
		void ValidateBuffer(std::vector<unsigned char> &buffer);

		void DecryptBufferIfNeeded(std::vector<unsigned char> &buffer, unsigned char version);

		std::vector<BMDTextureMesh*> ReadMeshes(BinaryReader *br, int meshCount);

		std::vector<BMDTextureAction*> ReadActions(BinaryReader *br, int actionCount);

		std::vector<BMDTextureBone*> ReadBones(BinaryReader *br, int boneCount, std::vector<BMDTextureAction*> &actions);
	};
}
