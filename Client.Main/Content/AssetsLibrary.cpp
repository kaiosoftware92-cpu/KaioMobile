#include "AssetsLibrary.h"

namespace Client::Main::Content
{

std::vector<std::wstring> AssetsLibrary::Models(10'000);

	AssetsLibrary::StaticConstructor::StaticConstructor()
	{
        
	}

AssetsLibrary::StaticConstructor AssetsLibrary::staticConstructor;
}
