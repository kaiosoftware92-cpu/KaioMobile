#include "MeteoriteSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../ScrollOfMeteoriteEffect.h"

using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *MeteoriteSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

		auto world = context.getWorld();
		unsigned short targetId = context.getTargetId();

		Vector3 *targetPosition;
		std::any target;
		if (targetId != 0 && world->TryGetWalkerById(targetId, target))
		{
			targetPosition = target::WorldPosition::Translation;
		}
		else
		{
			targetPosition = context.getCaster()->getWorldPosition()->Translation;
		}

		return new ScrollOfMeteoriteEffect(targetPosition);
	}
}
