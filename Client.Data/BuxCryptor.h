#pragma once

#include <vector>

namespace Client::Data
{
	class BuxCryptor
	{
	private:
		static const std::vector<unsigned char> s_buxCode;

	public:
		static std::vector<unsigned char> Convert(std::vector<unsigned char> &buffer);

		static void ConvertPerRecordInPlace(Span<unsigned char> *data, int recordSize);
	};
}
