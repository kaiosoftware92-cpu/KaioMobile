#include "WorldObjectFactory.h"
#include "../../Client.Data/OBJS/MapObject.h"
#include "../Constants.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Objects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main
{

ILogger *const WorldObjectFactory::_logger = ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ModelObject::getAppLoggerFactory()->CreateLogger(typeof(WorldObjectFactory));
ConcurrentDictionary<std::type_info, std::function<WorldObject*()>*> *const WorldObjectFactory::_ctorCache = new ConcurrentDictionary<std::type_info, std::function<WorldObject*()>*>();

	WorldObject *WorldObjectFactory::CreateMapTileObject(WorldControl *world, Client::Data::OBJS::IMapObject *obj)
	{
		auto objType = obj->getType();

		if (objType < 0 || objType >= world->getMapTileObjects().size())
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Object {0} not registered as map tile objects / Pos -> {1}:{2}", objType, static_cast<int>(obj->getPosition()->X / Constants::TERRAIN_SCALE), static_cast<int>(obj->getPosition()->Y / Constants::TERRAIN_SCALE)));
			return nullptr;
		}

		auto type = world->getMapTileObjects()[objType];

		if (type == nullptr)
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Object {0} not registered as map tile objects / Pos -> {1}:{2}", objType, static_cast<int>(obj->getPosition()->X / Constants::TERRAIN_SCALE), static_cast<int>(obj->getPosition()->Y / Constants::TERRAIN_SCALE)));
			return nullptr;
		}

		auto mapObj = CreateObject(world, type);

		mapObj->Type = objType;
		mapObj->Position = obj->getPosition();
		mapObj->Scale = obj->getScale();
		mapObj->Angle = new Vector3(MathHelper::ToRadians(obj->getAngle()->X), MathHelper::ToRadians(obj->getAngle()->Y), MathHelper::ToRadians(obj->getAngle()->Z));
		return mapObj;
	}

	WorldObject *WorldObjectFactory::CreateObject(WorldControl *world, std::type_info objectType)
	{
		std::invalid_argument::ThrowIfNull(world);
		auto obj = CreateInstance(objectType);
		world->getObjects()->Add(obj);
		return obj;
	}

	WorldObject *WorldObjectFactory::CreateObject(WorldObject *parent, std::type_info objectType)
	{
		std::invalid_argument::ThrowIfNull(parent);
		auto obj = CreateInstance(objectType);
		parent->getChildren()->Add(obj);
		return obj;
	}

	WorldObject *WorldObjectFactory::CreateInstance(std::type_info objectType)
	{
		// Cache parameterless ctor delegate to avoid reflection overhead on every spawn
		auto ctor = _ctorCache->GetOrAdd(objectType, static [&] (std::any t)
		{
			auto newExpr = Expression::New(t);
			auto castExpr = Expression::Convert(newExpr, typeof(WorldObject));
			return Expression::Lambda<std::function<WorldObject*()>*>(castExpr)->Compile();
		});
		return ctor();
	}
}
