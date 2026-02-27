#pragma once

#include <string>
#include <vector>
#include "stringhelper.h"
#include "tangible_filesystem.h"

namespace Client::Data
{
	template<typename T>
	class BaseReader
	{
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task<T> Load(string path)
		Task<T> *Load(const std::wstring &path)
		{
			if (!FileSystem::fileExists(path))
			{
				throw FileNotFoundException(StringHelper::formatSimple(L"File not found: {0}", path), path);
			}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			auto buffer = await File->ReadAllBytesAsync(path);

			return Read(buffer);
		}

	protected:
		virtual T Read(std::vector<unsigned char> &buffer) = 0;
	};
}
