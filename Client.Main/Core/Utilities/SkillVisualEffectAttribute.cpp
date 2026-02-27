#include "SkillVisualEffectAttribute.h"

namespace Client::Main::Core::Utilities
{

	unsigned short SkillVisualEffectAttribute::getSkillId() const
	{
		return SkillId;
	}

	SkillVisualEffectAttribute::SkillVisualEffectAttribute(unsigned short skillId)
	{
		SkillId = skillId;
	}
}
