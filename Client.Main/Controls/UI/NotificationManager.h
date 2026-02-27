#pragma once

#include "UIControl.h"
#include <string>
#include <vector>
#include <mutex>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class FloatingText; }

// NotificationManager.cs
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI
{
	/// <summary>
	/// Manages on-screen floating text notifications.
	/// </summary>
	class NotificationManager : public UIControl
	{
		// ──────────────────────────── Fields ────────────────────────────
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<FloatingText> _active = new List<FloatingText>();
		std::vector<FloatingText*> _active = std::vector<FloatingText*>();
		std::mutex _sync;

		Vector2 *_spawnCenter;
		float _latestTotalSeconds = 0;

		static constexpr float VERTICAL_GAP = 4.0f; // Vertical gap between notifications

		// ───────────────────────── Constructors ─────────────────────────
	public:
		virtual ~NotificationManager()
		{
			delete _spawnCenter;
		}

		NotificationManager();

		// ────────────────────────── Public API ──────────────────────────
		/// <summary>
		/// Adds a new notification, using the last known game time.
		/// </summary>
		void AddNotification(const std::wstring &text, Color *color);

		/// <summary>
		/// Adds a new notification at the specified game time.
		/// </summary>
		void AddNotification(const std::wstring &text, Color *color, GameTime *gameTime);

		// ──────────────────────── Private Methods ───────────────────────
	private:
		void AddNotificationInternal(const std::wstring &text, Color *color, float creationTime);

		/// <summary>
		/// Arranges notifications in a vertical stack without overlap.
		/// </summary>
		void RecalculateStack();

		// ───────────────────────── Overrides ──────────────────────────
	public:
		void Update(GameTime *gameTime) override;

		// Draw: empty because each FloatingText draws itself
	};
}
