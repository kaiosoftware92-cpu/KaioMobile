#pragma once

#include <string>
#include <vector>

namespace Client::Main::Content
{
	class AssetsLibrary final
	{
	public:
		static std::vector<std::wstring> Models;

	private:
		class StaticConstructor
		{
		public:
			StaticConstructor();
		};

	private:
		static AssetsLibrary::StaticConstructor staticConstructor;

	};
}
