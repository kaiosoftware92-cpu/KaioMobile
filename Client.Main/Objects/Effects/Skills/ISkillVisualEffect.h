#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WorldObject; }
namespace Client::Main::Objects::Effects::Skills { class SkillEffectContext; }

#nullable enable
namespace Client::Main::Objects::Effects::Skills
{
	/// <summary>
	/// Interface for skill visual effect factories.
	/// Classes implementing this interface and decorated with
	/// <see cref="Core.Utilities.SkillVisualEffectAttribute"/> will be
	/// automatically discovered and registered.
	/// </summary>
	class ISkillVisualEffect
	{
		/// <summary>
		/// Creates the visual effect for the skill.
		/// </summary>
		/// <param name="context">Context containing caster, target, and world information.</param>
		/// <returns>A WorldObject representing the effect, or null if effect cannot be created.</returns>
	public:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: WorldObject? CreateEffect(SkillEffectContext context);
		virtual WorldObject *CreateEffect(SkillEffectContext context) = 0;
	};
}
