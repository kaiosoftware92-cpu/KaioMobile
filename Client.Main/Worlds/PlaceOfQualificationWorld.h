#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(121, "Place of Qualification")] public class PlaceOfQualificationWorld : WalkableWorldControl
	class PlaceOfQualificationWorld : public WalkableWorldControl
	{
	public:
		PlaceOfQualificationWorld(); // 4TH QUEST

		void AfterLoad() override;
	};
}
