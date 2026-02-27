#pragma once

#include <string>

using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
	class S6EventWorldBase : public WalkableWorldControl
	{
	protected:
		S6EventWorldBase(short worldIndex, const std::wstring &name);

		virtual Vector2 *getDefaultSpawn() const;

	public:
		void AfterLoad() override;
	};
}
