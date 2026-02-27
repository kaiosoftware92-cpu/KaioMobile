#include "TwistingSlashSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../TwistingSlashEffect.h"

using namespace Client::Main::Core::Utilities;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *TwistingSlashSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

		return new TwistingSlashEffect(context.getCaster());
	}
}
