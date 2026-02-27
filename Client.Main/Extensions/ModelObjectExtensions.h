#pragma once

using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Objects;

namespace Client::Main::Extensions
{
	class ModelObjectExtensions final
	{
		/// <summary>
		/// Sets glow properties for monsters/NPCs with custom shader
		/// </summary>
	public:
		static void SetGlow(ModelObject *obj, Vector3 *color, float intensity);

		/// <summary>
		/// Disables glow effect
		/// </summary>
		static void DisableGlow(ModelObject *obj);

		/// <summary>
		/// Sets gold glow effect
		/// </summary>
		static void SetGoldGlow(ModelObject *obj, float intensity = 1.0f);

		/// <summary>
		/// Sets red glow effect
		/// </summary>
		static void SetRedGlow(ModelObject *obj, float intensity = 1.0f);

		/// <summary>
		/// Sets blue glow effect
		/// </summary>
		static void SetBlueGlow(ModelObject *obj, float intensity = 1.0f);

		/// <summary>
		/// Sets green glow effect
		/// </summary>
		static void SetGreenGlow(ModelObject *obj, float intensity = 1.0f);

		/// <summary>
		/// Sets purple glow effect
		/// </summary>
		static void SetPurpleGlow(ModelObject *obj, float intensity = 1.0f);

		/// <summary>
		/// Sets white glow effect
		/// </summary>
		static void SetWhiteGlow(ModelObject *obj, float intensity = 1.0f);

		/// <summary>
		/// Sets orange glow effect
		/// </summary>
		static void SetOrangeGlow(ModelObject *obj, float intensity = 1.0f);
	};
}
