#pragma once

namespace Client::Main::Core::Utilities
{
	/// <summary>
	/// Marks a class as a visual effect handler for a specific skill ID.
	/// The class must implement <see cref="Client.Main.Objects.Effects.Skills.ISkillVisualEffect"/>.
	/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [AttributeUsage(AttributeTargets.Class, AllowMultiple = true, Inherited = false)] public sealed class SkillVisualEffectAttribute : Attribute
	class SkillVisualEffectAttribute final : public Attribute
	{
	private:
		unsigned short SkillId = 0;

		/// <summary>
		/// Gets the skill ID that this effect handles.
		/// </summary>
	public:
		unsigned short getSkillId() const;

		/// <summary>
		/// Initializes a new instance of the <see cref="SkillVisualEffectAttribute"/> class.
		/// </summary>
		/// <param name="skillId">The skill ID to handle.</param>
		SkillVisualEffectAttribute(unsigned short skillId);
	};
}
