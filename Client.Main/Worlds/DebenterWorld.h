#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(95, "Debenter")] public class DebenterWorld : WalkableWorldControl
	class DebenterWorld : public WalkableWorldControl
	{
	public:
		DebenterWorld(); // DEBENTER (AKERON PART)

		void AfterLoad() override;
	};
}
