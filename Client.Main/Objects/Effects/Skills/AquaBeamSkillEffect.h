#pragma once

#include "ISkillVisualEffect.h"
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WorldObject; }
namespace Client::Main::Objects::Effects::Skills { class SkillEffectContext; }

#nullable enable
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{
	/// <summary>
	/// Factory for Aqua Beam skill visual effect (Skill ID 12).
	/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [SkillVisualEffect(12)] public sealed class AquaBeamSkillEffect : ISkillVisualEffect
	class AquaBeamSkillEffect final : public ISkillVisualEffect
	{
	public:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
		WorldObject *CreateEffect(SkillEffectContext context) override;
	};
}
