#pragma once

using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Worlds
{
	class LorenMarketEventSquareWorld : public WalkableWorldControl
	{
	public:
		LorenMarketEventSquareWorld(); // LOREN MARKET & EVENT SQUARE (01)

		void AfterLoad() override;
	};
}
