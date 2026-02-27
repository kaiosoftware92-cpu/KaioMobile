//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BloodCastleTimeControl.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Models;

namespace Client::Main::Controls::UI::Game
{

bool BloodCastleTimeControl::IsEventActive = false;
Color *const BloodCastleTimeControl::Theme::BgDark = new Color(16, 20, 26, 220);
Color *const BloodCastleTimeControl::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const BloodCastleTimeControl::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const BloodCastleTimeControl::Theme::Accent = new Color(212, 175, 85);
Color *const BloodCastleTimeControl::Theme::TextNormal = new Color(255, 150, 0);
Color *const BloodCastleTimeControl::Theme::TextUrgent = new Color(255, 32, 32);
Color *const BloodCastleTimeControl::Theme::TextWhite = new Color(240, 240, 245);
BloodCastleTimeControl *BloodCastleTimeControl::_instance;

	bool BloodCastleTimeControl::getIsEventActive()
	{
		return IsEventActive;
	}

	void BloodCastleTimeControl::setIsEventActive(bool value)
	{
		IsEventActive = value;
	}

	BloodCastleTimeControl::BloodCastleTimeControl()
	{
		Point tempVar(WINDOW_WIDTH, WINDOW_HEIGHT);
		setControlSize(&tempVar);
		setViewSize(getControlSize());
		setAutoViewSize(false);
		setInteractive(false);
		setVisible(false);
		// Position at top-right
		setAlign(ControlAlign::Top | ControlAlign::Right);
		setX(-10); // Offset from right edge
		setY(10); // Offset from top edge
	}

	bool BloodCastleTimeControl::getNonDisposable() const
	{
		return true;
	}

	BloodCastleTimeControl *BloodCastleTimeControl::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new BloodCastleTimeControl();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BloodCastleTimeControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
		_font = GraphicsManager::getInstance()->getFont();
	}

	void BloodCastleTimeControl::Draw(GameTime *gameTime)
	{
		if (!getVisible() || getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		auto sb = GraphicsManager::getInstance()->getSprite();
		auto pixel = GraphicsManager::getInstance()->getPixel();
		if (pixel == nullptr || _font == nullptr)
		{
			return;
		}

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var scope = new SpriteBatchScope(sb, SpriteSortMode.Deferred, BlendState.AlphaBlend, GraphicsManager.GetQualityLinearSamplerState(), transform: UiScaler.SpriteTransform);
		{
			auto scope = SpriteBatchScope(sb, SpriteSortMode::Deferred, BlendState::AlphaBlend, GraphicsManager::GetQualityLinearSamplerState(), nullptr, nullptr, nullptr, std::make_optional(UiScaler::getSpriteTransform()));;
        
			auto rect = getDisplayRectangle();
        
			// Background
			sb->Draw(pixel, rect, Theme::BgDark);
			Rectangle tempVar(rect->X, rect->Y, rect->Width, 1);
			sb->Draw(pixel, &tempVar, Theme::BorderOuter);
			Rectangle tempVar2(rect->X, rect->Bottom - 1, rect->Width, 1);
			sb->Draw(pixel, &tempVar2, Theme::BorderOuter);
			Rectangle tempVar3(rect->X, rect->Y, 1, rect->Height);
			sb->Draw(pixel, &tempVar3, Theme::BorderOuter);
			Rectangle tempVar4(rect->Right - 1, rect->Y, 1, rect->Height);
			sb->Draw(pixel, &tempVar4, Theme::BorderOuter);
        
			// Inner border
			Rectangle tempVar5(rect->X + 1, rect->Y + 1, rect->Width - 2, 1);
			sb->Draw(pixel, &tempVar5, Theme::BorderInner * 0.5f);
        
			float scale = 0.35f;
			float scaleBig = 0.50f;
			float y = rect->Y + 10;
        
			// Monster count (if set)
			if (_maxMonsters != 65535)
			{
				std::wstring monsterText = StringHelper::formatSimple(L"Monsters: {0} / {1}", _killedMonsters, _maxMonsters);
				Vector2 *monsterSize = _font->MeasureString(monsterText) * scale;
				float monsterX = rect->X + (rect->Width - monsterSize->X) / 2.0f;
				DrawTextWithShadow(sb, _font, monsterText, monsterX, y, scale, Theme::TextNormal);
				y += _font->LineSpacing * scale + 4;
			}
        
			// "Remaining Time" label
			std::wstring label = L"Remaining Time";
			Vector2 *labelSize = _font->MeasureString(label) * scale;
			float labelX = rect->X + (rect->Width - labelSize->X) / 2.0f;
			DrawTextWithShadow(sb, _font, label, labelX, y, scale, Theme::TextWhite);
			y += _font->LineSpacing * scale + 6;
        
			// Time display (use bigger scale for time)
			Color *timeColor = _timeState == TIME_STATE_URGENT ? Theme::TextUrgent : Theme::TextNormal;
			Vector2 *timeSize = _font->MeasureString(_timeText) * scaleBig;
			float timeX = rect->X + (rect->Width - timeSize->X) / 2.0f;
			DrawTextWithShadow(sb, _font, _timeText, timeX, y, scaleBig, timeColor);
		}
	}

	void BloodCastleTimeControl::SetTime(int remainingSeconds)
	{
		_remainingTimeSeconds = remainingSeconds;
		int minutes = _remainingTimeSeconds / 60;
		int seconds = _remainingTimeSeconds % 60;
		int worldTimeSec = static_cast<int>(FPSCounter::getInstance()->getWorldTime() / 1000.0f) % 60;
		_timeText = std::wstring::Format(L"{0:D2}:{1:D2}:{2:D2}", minutes, seconds, worldTimeSec);

		_timeState = minutes < 5 ? TIME_STATE_URGENT : TIME_STATE_NORMAL;
	}

	void BloodCastleTimeControl::SetKillMonsterStatus(int killed, int maxKill)
	{
		_killedMonsters = killed;
		_maxMonsters = maxKill;
	}

	void BloodCastleTimeControl::ShowWindow()
	{
		setVisible(true);
		setIsEventActive(true); // Open the bridge when event starts
	}

	void BloodCastleTimeControl::HideWindow()
	{
		setVisible(false);
		setIsEventActive(false); // Close the bridge when event ends
		_remainingTimeSeconds = 0;
		_killedMonsters = 0;
		_maxMonsters = 65535;
		_timeState = TIME_STATE_NORMAL;
	}

	void BloodCastleTimeControl::DrawTextWithShadow(SpriteBatch *sb, SpriteFont *font, const std::wstring &text, float x, float y, float scale, Color *color)
	{
		Vector2 tempVar(x + 1, y + 1);
		sb->DrawString(font, text, &tempVar, Color::Black * 0.6f, 0.0f, Vector2::Zero, scale, SpriteEffects::None, 0.0f);
		Vector2 tempVar2(x, y);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
