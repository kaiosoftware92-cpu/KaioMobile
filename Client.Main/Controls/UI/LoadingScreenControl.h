#pragma once

#include "../GameControl.h"
#include <string>
#include <vector>

using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game
{
	class LoadingScreenControl : public GameControl
	{
	private:
		SpriteFont *_font;
		std::wstring _pendingMessage = L"Loading...";
		float _progress = 0.0f; // Value from 0 to 1
		BasicEffect *_basicEffect; // For drawing the progress bar

		// Progress bar constants
		static constexpr int ProgressBarHeight = 20; // Slightly smaller for GameScene
		static constexpr int ProgressBarMargin = 100; // Margin from screen edges
		static constexpr int ProgressBarYOffset = 50; // Offset from the bottom of the screen

	public:
		virtual ~LoadingScreenControl()
		{
			delete _font;
			delete _basicEffect;
		}

		std::wstring getMessage() const;
		void setMessage(const std::wstring &value);

		float getProgress() const;
		void setProgress(float value);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		std::vector<VertexPositionColor*> CreateRectangleVertices(Vector2 *pos, Vector2 *size, Color *color);

		void DrawProgressBar();

	public:
		void Draw(GameTime *gameTime) override;
	};
}
