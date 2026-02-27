#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(94, "Uruk Mountain 2")] public class UrukMountain2World : WalkableWorldControl
	class UrukMountain2World : public WalkableWorldControl
	{
	public:
		UrukMountain2World();

		void AfterLoad() override;
	};
}
