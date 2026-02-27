#include "TwisterSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../ScrollOfTwisterEffect.h"

using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *TwisterSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

		Vector3 *center = context.getCaster()->getWorldPosition()->Translation;
		std::optional<Vector3*> &targetPosition = context.getTargetPosition();
		WalkerObject target;
		if (!targetPosition && context.getTargetId() != 0 && context.getWorld()->TryGetWalkerById(context.getTargetId(), target))
		{
			targetPosition = target::WorldPosition::Translation;
		}

		return new ScrollOfTwisterEffect(context.getCaster(), center, targetPosition);
	}
}
