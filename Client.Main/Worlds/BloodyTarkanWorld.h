#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(140, "Bloody Tarkan")] public class BloodyTarkanWorld : WalkableWorldControl
	class BloodyTarkanWorld : public WalkableWorldControl
	{
	public:
		BloodyTarkanWorld(); // BLOODY TARKAN

		void AfterLoad() override;
	};
}
