#pragma once

using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Objects::Worlds::Login;

namespace Client::Main::Worlds
{
	class LoginWorld : public TourWorldControl
	{
	public:
		LoginWorld();

	protected:
		void CreateMapTileObjects() override;
	};
}
