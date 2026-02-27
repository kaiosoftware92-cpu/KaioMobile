#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(134, "Ashen Aida")] public class AshenAidaWorld : WalkableWorldControl
	class AshenAidaWorld : public WalkableWorldControl
	{
	public:
		AshenAidaWorld(); // ASHEN AIDA (GRAY AIDA)

		void AfterLoad() override;
	};
}
