#include "InfernoSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../ScrollOfInfernoEffect.h"

using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *InfernoSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

		Vector3 *center = context.getCaster()->getWorldPosition()->Translation;
		return new ScrollOfInfernoEffect(context.getCaster(), center);
	}
}
