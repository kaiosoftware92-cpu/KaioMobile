#pragma once

#include "../../TextureControl.h"
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::Game::Hud { class MainHPStatusControl; }
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Hud
{
	class MainHPControl : public TextureControl
	{
	private:
		MainHPStatusControl *const _progress;
		// Store the label separately (do not add it to the Controls list)
		LabelControl *const _label;
		int _currentHP = 0;
		int _maxHP = 0;
		float _targetPercentage = 0;
		static constexpr float LerpSpeed = 5.0f;

	public:
		virtual ~MainHPControl()
		{
			delete _progress;
			delete _label;
		}

		int getCurrentHP() const;
		void setCurrentHP(int value);

		int getMaxHP() const;
		void setMaxHP(int value);

		MainHPControl();

		void UpdatePercent();

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		void CenterLabel();

	public:
		void SetValues(int current, int max); // Convenience setter

		void DrawLabel(GameTime *gameTime);
	};
}
