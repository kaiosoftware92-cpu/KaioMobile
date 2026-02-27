#include "NotificationManager.h"
#include "FloatingText.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI
{

	NotificationManager::NotificationManager()
	{
		setVisible(true);
		setInteractive(false);

		_spawnCenter = new Vector2(UiScaler::getVirtualSize()->X * 0.5f, UiScaler::getVirtualSize()->Y * 0.75f);
	}

	void NotificationManager::AddNotification(const std::wstring &text, Color *color)
	{
		AddNotificationInternal(text, color, _latestTotalSeconds);
	}

	void NotificationManager::AddNotification(const std::wstring &text, Color *color, GameTime *gameTime)
	{
		AddNotificationInternal(text, color, static_cast<float>(gameTime->TotalGameTime.TotalSeconds));
	}

	void NotificationManager::AddNotificationInternal(const std::wstring &text, Color *color, float creationTime)
	{
		if (StringHelper::isEmptyOrWhiteSpace(text))
		{
			return;
		}

		{
			std::scoped_lock<std::mutex> lock(_sync);
			auto note = new FloatingText(text, color, _spawnCenter, creationTime);
			_active.Insert(0, note);

			if (getParent() != nullptr)
			{
				getParent()->getControls()->Add(note);
			}

			RecalculateStack();

//C# TO C++ CONVERTER TODO TASK: A 'delete note' statement was not added since note was passed to a method or constructor. Handle memory management manually.
		}
	}

	void NotificationManager::RecalculateStack()
	{
		float currentY = _spawnCenter->Y;
		for (auto note : _active)
		{
			note->SetCenterY(currentY);
			currentY -= (note->getScaledHeight() + VERTICAL_GAP);
		}
	}

	void NotificationManager::Update(GameTime *gameTime)
	{
		_latestTotalSeconds = static_cast<float>(gameTime->TotalGameTime.TotalSeconds);
		bool removedAny = false;

		{
			std::scoped_lock<std::mutex> lock(_sync);
			for (int i = _active.size() - 1; i >= 0; i--)
			{
				auto note = _active[i];
				if (!note->getVisible() || note->Status == GameControlStatus::Disposed)
				{
					if (getParent() != nullptr)
					{
						getParent()->getControls()->Remove(note);
					}

					_active.erase(_active.begin() + i);
					removedAny = true;
				}
			}

			if (removedAny)
			{
				RecalculateStack();
			}
		}
	}
}
