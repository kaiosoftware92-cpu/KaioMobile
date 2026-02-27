#include "ATTReader.h"
#include "TerrainAttribute.h"
#include "../FileCryptor.h"
#include "../Constants.h"
#include "TWFlags.h"

namespace Client::Data::ATT
{

const std::vector<unsigned char> ATTReader::MASK = {0xFC, 0xCF, 0xAB};

	TerrainAttribute *ATTReader::Read(std::vector<unsigned char> &buffer)
	{
		if (buffer.size() > 4 && buffer[0] == static_cast<unsigned char>(L'A') && buffer[1] == static_cast<unsigned char>(L'T') && buffer[2] == static_cast<unsigned char>(L'T') && buffer[3] == 1)
		{
			std::vector<unsigned char> enc(buffer.size() - 4);
			Buffer->BlockCopy(buffer, 4, enc, 0, enc.size());
			buffer = ModulusCryptor::ModulusCryptor::Decrypt(enc);
		}
		else
		{
			buffer = FileCryptor::Decrypt(buffer);
		}

		int bufferLength = buffer.size();
		int terrainSize = Constants::TERRAIN_SIZE;
		int expectedSize = terrainSize * terrainSize + 4;
		int expectedExtendedSize = terrainSize * terrainSize * 2 + 4;

		if (bufferLength != expectedSize && bufferLength != expectedExtendedSize)
		{
			throw FileLoadException(StringHelper::formatSimple(L"Unexpected file size. Expected: {0} or for extended ver: {1}. Current: {2}", expectedSize, expectedExtendedSize, bufferLength));
		}

		for (int i = 0; i < bufferLength; i++)
		{
			buffer[i] ^= MASK[i % MASK.size()];
		}

		bool isExtended = bufferLength == expectedExtendedSize;

		unsigned char version = buffer[0];
		unsigned char index = buffer[1];
		unsigned char width = buffer[2];
		unsigned char height = buffer[3];

		if (version != 0)
		{
			throw FileLoadException(StringHelper::formatSimple(L"Unknown version. Expected 0 and Received {0}.", version));
		}

		if (width != 255 || height != 255)
		{
			throw FileLoadException(StringHelper::formatSimple(L"Invalid width or height. Expected 255x255 and Received {0}x{1}.", width, height));
		}

		TerrainAttribute *model = new TerrainAttribute();
		model->setVersion(version);
		model->setIndex(index);
		model->setWidth(width);
		model->setHeight(height);

		int offset = 4;
		for (int i = 0; i < Constants::TERRAIN_SIZE * Constants::TERRAIN_SIZE; i++)
		{
			unsigned short b;
			if (isExtended)
			{
				if (offset + 2 > bufferLength)
				{
					delete model;
					throw FileLoadException(StringHelper::formatSimple(L"Unexpected end of buffer while reading extended TerrainWall at index {0}.", i));
				}
				b = BitConverter::ToUInt16(buffer, offset);
				offset += 2;
			}
			else
			{
				if (offset + 1 > bufferLength)
				{
					delete model;
					throw FileLoadException(StringHelper::formatSimple(L"Unexpected end of buffer while reading TerrainWall at index {0}.", i));
				}
				b = buffer[offset];
				offset += 1;
			}

			b &= 0xFF;

			if (b >= 0x80)
			{
				delete model;
				throw FileLoadException(StringHelper::formatSimple(L"Invalid value at TW index {0}. Expected 0-127 and Received {1}.", i, b));
			}

			model->getTerrainWall()[i] = static_cast<TWFlags>(b);
		}

//C# TO C++ CONVERTER TODO TASK: A 'delete model' statement was not added since model was used in a 'return' or 'throw' statement.
		return model;
	}
}
