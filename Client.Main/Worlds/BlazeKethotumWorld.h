#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(136, "Blaze Kethotum")] public class BlazeKethotumWorld : WalkableWorldControl
	class BlazeKethotumWorld : public WalkableWorldControl
	{
	public:
		BlazeKethotumWorld(); // BLAZE KETHOTUM (BURNING KETHOTUM)

		void AfterLoad() override;
	};
}
