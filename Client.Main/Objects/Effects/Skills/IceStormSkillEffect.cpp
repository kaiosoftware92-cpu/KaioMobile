#include "IceStormSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../ScrollOfIceStormEffect.h"

using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *IceStormSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

		std::optional<Vector3> tempVar = context.getTargetPosition();
		Vector3 *center = tempVar ? tempVar : context.getCaster()->getWorldPosition()->Translation;
		return new ScrollOfIceStormEffect(context.getCaster(), center);
	}
}
