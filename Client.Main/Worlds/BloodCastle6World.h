#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(16, "Blood Castle 6")] public class BloodCastle6World : WalkableWorldControl
	class BloodCastle6World : public WalkableWorldControl
	{
	public:
		BloodCastle6World(); // All BC1-7 use World12

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void AfterLoad() override;
	};
}
