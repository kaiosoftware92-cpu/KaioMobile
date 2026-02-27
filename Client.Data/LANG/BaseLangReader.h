#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include "stringhelper.h"

using namespace ICSharpCode::SharpZipLib::Zip;

namespace Client::Data::LANG
{
	template<typename T>
	class BaseLangReader
	{

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task<T> Load(ZipFile zFile, string path)
		Task<T> *Load(ZipFile *zFile, const std::wstring &path)
		{
			auto zEntry = zFile->GetEntry(path);
			if (zEntry == nullptr)
			{
				throw std::runtime_error(StringHelper::formatSimple(L"Entry {0} not found", path));
			}

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var ms = new MemoryStream();
			{
				auto ms = MemoryStream();;
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				await zFile->GetInputStream(zEntry).CopyToAsync(ms);
				return Read(ms.ToArray());
			}
		}

	protected:
		virtual T Read(std::vector<unsigned char> &buffer) = 0;
	};
}
