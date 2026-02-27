#include "AquaBeamSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../ScrollOfAquaBeamEffect.h"

using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *AquaBeamSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

		std::optional<Vector3*> targetPosition;
		WalkerObject target;
		if (context.getTargetId() != 0 && context.getWorld()->TryGetWalkerById(context.getTargetId(), target))
		{
			targetPosition = target::WorldPosition::Translation;
		}

		return new ScrollOfAquaBeamEffect(context.getCaster(), targetPosition);
	}
}
