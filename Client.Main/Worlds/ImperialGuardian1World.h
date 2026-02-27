#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(72, "Imperial Guardian")] public class ImperialGuardian1World : WalkableWorldControl
	class ImperialGuardian1World : public WalkableWorldControl
	{
	public:
		ImperialGuardian1World(); // IMPERIAL GUARDIAN (GAION)

		void AfterLoad() override;
	};
}
