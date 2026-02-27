#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(91, "Acheron")] public class AcheronWorld : WalkableWorldControl
	class AcheronWorld : public WalkableWorldControl
	{
	public:
		AcheronWorld(); // AKERON (ALKMAR, UBAID & ARKA WAR)

		void AfterLoad() override;
	};
}
