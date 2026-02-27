#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(70, "Imperial Guardian 3")] public class ImperialGuardian3World : WalkableWorldControl
	class ImperialGuardian3World : public WalkableWorldControl
	{
	public:
		ImperialGuardian3World(); // IMPERIAL GUARDIAN (GAION)

		void AfterLoad() override;
	};
}
