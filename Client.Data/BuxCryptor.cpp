#include "BuxCryptor.h"

namespace Client::Data
{

const std::vector<unsigned char> BuxCryptor::s_buxCode = {0xfc, 0xcf, 0xab};

	std::vector<unsigned char> BuxCryptor::Convert(std::vector<unsigned char> &buffer)
	{
		// Same behavior as original: XOR with repeating key, starting at index 0 for each converted block.
		auto dst = std::vector<unsigned char>(buffer.size());
		for (int i = 0; i < buffer.size(); i++)
		{
			dst[i] = static_cast<unsigned char>(buffer[i] ^ s_buxCode[i % s_buxCode.size()]);
		}
		return dst;
	}

	void BuxCryptor::ConvertPerRecordInPlace(Span<unsigned char> *data, int recordSize)
	{
		for (int i = 0; i < data->Length; i++)
		{
			int j = i % recordSize;
			data[i] = static_cast<unsigned char>(data[i] ^ s_buxCode[j % s_buxCode.size()]);
		}
	}
}
