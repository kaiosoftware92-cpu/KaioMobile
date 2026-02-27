#pragma once

#include <string>
#include <stdexcept>
#include "tangible_filesystem.h"

using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Effects;

namespace Client::Main::Core::Utilities
{
	class Utils final
	{
	public:
		static std::wstring GetActualPath(const std::wstring &path);
		static SpriteObject *GetEffectByCode(EffectType e);

	};
}
