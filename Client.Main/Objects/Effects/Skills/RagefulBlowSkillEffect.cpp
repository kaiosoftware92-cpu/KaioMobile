#include "RagefulBlowSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../RagefulBlowEffect.h"

using namespace Client::Main::Core::Utilities;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *RagefulBlowSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

		return new RagefulBlowEffect(context.getCaster(), context.getTargetPosition());
	}
}
