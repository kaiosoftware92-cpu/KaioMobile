#pragma once

#include <string>
#include <vector>

using namespace Client::Main::Configuration;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Monsters;
using namespace Client::Main::Objects::Worlds::Lorencia;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(0, "Lorencia")] public class LorenciaWorld : WalkableWorldControl
	class LorenciaWorld : public WalkableWorldControl
	{
	private:
		BirdManager *_birdManager;
		LorenciaLeafAmbientEffect *_leafEffect;

		// Flag to track if the player is already in the pub area
		bool isInPubArea = false;
		std::wstring pubMusicPath = L"Music/Pub.mp3";

	public:
		LorenciaWorld();

		void AfterLoad() override;

	protected:
		void CreateMapTileObjects() override;

	public:
		void Update(GameTime *time) override;

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		virtual ~LorenciaWorld();
	};
}
