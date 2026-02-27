#include "BMDGateReader.h"
#include "BMDGate.h"
#include "../BuxCryptor.h"

namespace Client::Data::BMD
{

	std::vector<BMDGate> BMDGateReader::Read(std::vector<unsigned char> &buffer)
	{
		int sizeGate = System::Runtime::InteropServices::Marshal::SizeOf<BMDGate>();

		auto decrypted = static_cast<std::vector<unsigned char>>(buffer.Clone());

		BuxCryptor::ConvertPerRecordInPlace(decrypted, sizeGate);

		auto span = MemoryMarshal::Cast<unsigned char, BMDGate>(decrypted.AsSpan());

		return span->ToArray();
	}
}
