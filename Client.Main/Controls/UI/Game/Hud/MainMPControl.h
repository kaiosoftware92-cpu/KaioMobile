#pragma once

#include "../../TextureControl.h"
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::Game::Hud { class MainMPStatusControl; }
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Hud
{
	class MainMPControl : public TextureControl
	{
	private:
		MainMPStatusControl *const _progress;
		// Store the label separately so it can be drawn last.
		LabelControl *const _label;
		int _currentMP = 0;
		int _maxMP = 0;
		float _targetPercentage = 0;
		static constexpr float LerpSpeed = 5.0f;

	public:
		virtual ~MainMPControl()
		{
			delete _progress;
			delete _label;
		}

		int getCurrentMP() const;
		void setCurrentMP(int value);
		int getMaxMP() const;
		void setMaxMP(int value);

		MainMPControl();

		void UpdatePercent();

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		void CenterLabel();

	public:
		void SetValues(int current, int max);

		void DrawLabel(GameTime *gameTime);
	};
}
