#pragma once

#include <stdexcept>
#include <typeinfo>
#include <functional>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::OBJS { class IMapObject; }

using namespace Client::Main::Controls;
using namespace Client::Main::Objects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main
{
	class WorldObjectFactory final
	{
	private:
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		static ILogger *const _logger;
		static ConcurrentDictionary<std::type_info, std::function<WorldObject*()>*> *const _ctorCache;

	public:
		static WorldObject *CreateMapTileObject(WorldControl *world, Client::Data::OBJS::IMapObject *obj);

		static WorldObject *CreateObject(WorldControl *world, std::type_info objectType);

		static WorldObject *CreateObject(WorldObject *parent, std::type_info objectType);

	private:
		static WorldObject *CreateInstance(std::type_info objectType);
	};
}
