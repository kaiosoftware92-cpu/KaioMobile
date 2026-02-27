#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(13, "Blood Castle 3")] public class BloodCastle3World : WalkableWorldControl
	class BloodCastle3World : public WalkableWorldControl
	{
	public:
		BloodCastle3World(); // All BC1-7 use World12

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void AfterLoad() override;
	};
}
