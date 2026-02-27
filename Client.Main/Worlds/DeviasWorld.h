#pragma once

#include <vector>

using namespace Client::Main::Configuration;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Worlds::Devias;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(2, "Devias")] public class DeviasWorld : WalkableWorldControl
	class DeviasWorld : public WalkableWorldControl
	{
	private:
		DeviasSnowAmbientEffect *_snowEffect;
	public:
		DeviasWorld();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void AfterLoad() override;

	protected:
		void CreateMapTileObjects() override;

	public:
		virtual ~DeviasWorld();
	};
}
