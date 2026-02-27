#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(69, "Imperial Guardian 4")] public class ImperialGuardian4World : WalkableWorldControl
	class ImperialGuardian4World : public WalkableWorldControl
	{
	public:
		ImperialGuardian4World(); // IMPERIAL GUARDIAN (GAION)

		void AfterLoad() override;
	};
}
