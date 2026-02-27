#include "BinaryReaderExtensions.h"

namespace Client::Data
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public static string ReadString(this BinaryReader br, int length, Encoding? encoding = null)
	std::wstring BinaryReaderExtensions::ReadString(BinaryReader *br, int length, Encoding *encoding)
	{
		_ = (encoding != nullptr) ? encoding : Encoding::ASCII;
		auto buff = br->ReadBytes(length);
		auto idx = Array::IndexOf(buff, static_cast<unsigned char>(0));
		return Encoding::ASCII->GetString(buff, 0, idx > 0 ? idx : buff->Length);
	}
}
