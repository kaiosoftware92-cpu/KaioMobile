#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(123, "Kubera Mine")] public class KuberaMineWorld : WalkableWorldControl
	class KuberaMineWorld : public WalkableWorldControl
	{
	public:
		KuberaMineWorld(); // KUBERA MINE

		void AfterLoad() override;
	};
}
