#include "FlameSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../ScrollOfFlameEffect.h"

using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *FlameSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

		auto world = context.getWorld();
		Vector3 *center;

		if (context.getTargetPosition())
		{
			center = context.getTargetPosition().value();
		}
		else
		{
			std::any target;
			if (context.getTargetId() != 0 && world->TryGetWalkerById(context.getTargetId(), target))
			{
				center = target::WorldPosition::Translation;
			}
			else
			{
				center = context.getCaster()->getWorldPosition()->Translation;
			}
		}

		if (world->Terrain != nullptr)
		{
			float groundZ = world->Terrain.RequestTerrainHeight(center->X, center->Y);
			center = new Vector3(center->X, center->Y, groundZ);
		}

		bool isTargeted = context.getTargetId() != 0;
		bool dealsDamage = context.getCaster()->getIsMainWalker();

		delete center;
		return new ScrollOfFlameEffect(center, isTargeted, dealsDamage);
	}
}
