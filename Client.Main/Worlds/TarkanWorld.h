#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Worlds::Tarkan;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(8, "Tarkan")] public class TarkanWorld : WalkableWorldControl
	class TarkanWorld : public WalkableWorldControl
	{
	public:
		TarkanWorld(); // TARKAN

		void AfterLoad() override;

	protected:
		void CreateMapTileObjects() override;
	};
}
