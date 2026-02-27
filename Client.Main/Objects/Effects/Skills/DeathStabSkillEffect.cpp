#include "DeathStabSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../../WalkerObject.h"
#include "../DeathStabEffect.h"

using namespace Client::Main::Core::Utilities;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *DeathStabSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: WalkerObject? target = null;
		WalkerObject *target = nullptr;
		if (context.getTargetId() != 0)
		{
			context.getWorld()->TryGetWalkerById(context.getTargetId(), target);
		}

		return new DeathStabEffect(context.getCaster(), target);
	}
}
