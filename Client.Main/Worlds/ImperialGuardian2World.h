#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(71, "Imperial Guardian 2")] public class ImperialGuardian2World : WalkableWorldControl
	class ImperialGuardian2World : public WalkableWorldControl
	{
	public:
		ImperialGuardian2World(); // IMPERIAL GUARDIAN (GAION)

		void AfterLoad() override;
	};
}
