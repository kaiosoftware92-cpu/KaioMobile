#pragma once

#include <vector>

using namespace Client::Main::Configuration;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Monsters;
using namespace Client::Main::Objects::NPCS;
using namespace Client::Main::Objects::Worlds::Noria;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(3, "Noria")] public class NoriaWorld : WalkableWorldControl
	class NoriaWorld : public WalkableWorldControl
	{
	private:
		ButterflyManager *_butterflyManager;
		NoriaLeafAmbientEffect *_leafEffect;

	public:
		NoriaWorld();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void AfterLoad() override;

	protected:
		void CreateMapTileObjects() override;

	public:
		void Update(GameTime *time) override;

		virtual ~NoriaWorld();
	};
}
