#pragma once

#include "../../UIControl.h"

using namespace Client::Main::Models;
using namespace Client::Main::Worlds;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Map
{
	class MapListControl : public UIControl
	{
	private:
		static constexpr int InnerPadding = 10;
		static constexpr int ButtonSpacing = 0;
		static constexpr float ButtonFontSize = 10.0f;

	public:
		MapListControl();

		/// <summary>
		/// Adds map buttons to the control.
		/// </summary>
	private:
		void AddButtons();

	public:
		void Update(GameTime *gameTime) override;

		/// <summary>
		/// Arranges the map buttons in a vertical column with the specified inner padding.
		/// </summary>
	private:
		void ArrangeMapButtons();

	public:
		void Draw(GameTime *gameTime) override;
	};
}
