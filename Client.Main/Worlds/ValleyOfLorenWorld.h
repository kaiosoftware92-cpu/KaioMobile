#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(30, "Valley of Loren")] public class ValleyOfLorenWorld : WalkableWorldControl
	class ValleyOfLorenWorld : public WalkableWorldControl
	{
	public:
		ValleyOfLorenWorld(); // VALLEY OF LOREN

		void AfterLoad() override;
	};
}
