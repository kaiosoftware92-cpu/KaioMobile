#pragma once

#include <vector>

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Worlds::Atlans;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [WorldInfo(7, "Atlans")] public class AtlansWorld : WalkableWorldControl
	class AtlansWorld : public WalkableWorldControl
	{
	private:
		BoidManager *_boidManager;

	public:
		AtlansWorld();
		void AfterLoad() override;

	protected:
		void CreateMapTileObjects() override;

	public:
		void Update(GameTime *time) override;

		virtual ~AtlansWorld();
	};
}
