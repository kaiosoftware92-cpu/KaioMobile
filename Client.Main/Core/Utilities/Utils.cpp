#include "Utils.h"

using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Effects;

namespace Client::Main::Core::Utilities
{

	std::wstring Utils::GetActualPath(const std::wstring &path)
	{
		if (FileSystem::fileExists(path))
		{
			return path;
		}
		std::wstring directory = FileSystem::getDirectoryName(path);
		std::wstring fileName = FileSystem::getFileName(path);
		if (FileSystem::directoryExists(directory))
		{
			for (auto file : Directory::GetFiles(directory))
			{
//C# TO C++ CONVERTER TODO TASK: The following .NET 'String.Equals' reference is not converted:
				if (std::wstring::Equals(FileSystem::getFileName(file), fileName, StringComparison::OrdinalIgnoreCase))
				{
					return file;
				}
			}
		}
		return path;
	}

	SpriteObject *Utils::GetEffectByCode(EffectType e)
	{
		switch (e)
		{
			case EffectType::Light:
				return new LightEffect();
			case EffectType::TargetPosition1:
				return new TargetPosition1();
			default:
				throw std::runtime_error("Effect code now exists");
		}
	}
}
