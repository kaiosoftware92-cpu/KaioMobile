#pragma once

#include "../Client.Main.Objects.ModelObject.h"

#nullable enable
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Ghosted weapon model used by Twisting Slash to mimic the original wheel weapon shadow.
	/// </summary>
	class TwistingSlashWeaponShadow final : public ModelObject
	{
	public:
		TwistingSlashWeaponShadow();
	};
}
