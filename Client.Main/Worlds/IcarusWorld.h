#pragma once

#include <string>
#include <unordered_map>

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Worlds::Icarus;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(10, "Icarus")] public class IcarusWorld : WalkableWorldControl
	class IcarusWorld : public WalkableWorldControl
	{
	private:
		static Color *const CLEAR_COLOR;
		// private CloudLightEffect _cloudLight;
		// private JointThunderEffect _jointThunder;
		SkyCloudSystem *_skyCloudSystem;

	public:
		virtual ~IcarusWorld()
		{
			delete _skyCloudSystem;
		}

		IcarusWorld();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void AfterLoad() override;

	protected:
		void CreateMapTileObjects() override;

	public:
		void Update(GameTime *time) override;

		void Draw(GameTime *time) override;
	};
}
