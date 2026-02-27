#pragma once

#include "WorldControl.h"
#include <cmath>

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Monsters;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls
{
	/// <summary>
	/// Extends WorldControl to support click‐to‐move gameplay.
	/// </summary>
	class WalkableWorldControl : public WorldControl
	{
	private:
		WalkerObject *Walker;
		unsigned char MouseTileX = 0;
		unsigned char MouseTileY = 0;
		float ExtraHeight = 0;
		int HeroTile = 0;

		// --- Fields ---

		CursorObject *_cursor;
		float _cursorNextMoveTime = 0;
		int _previousScrollValue = 0;
		float _targetCameraDistance = 0;

		// --- Mouse tile caching for performance ---
		Vector2 *_lastMouseInBackBuffer = new Vector2(-1, -1);
		Vector3 *_lastCameraPosition;

		// --- Properties ---

		/// <summary>
		/// The player's walker object.
		/// </summary>
	public:
		virtual ~WalkableWorldControl()
		{
			delete _cursor;
			delete _lastMouseInBackBuffer;
			delete _lastCameraPosition;
		}

		WalkerObject *getWalker() const;
		void setWalker(WalkerObject *value);

		/// <summary>
		/// The X coordinate of the tile currently under the mouse.
		/// </summary>
		unsigned char getMouseTileX() const;
		void setMouseTileX(unsigned char value);

		/// <summary>
		/// The Y coordinate of the tile currently under the mouse.
		/// </summary>
		unsigned char getMouseTileY() const;
		void setMouseTileY(unsigned char value);

		/// <summary>
		/// Height offset applied when placing the cursor above terrain.
		/// </summary>
		float getExtraHeight() const;
		void setExtraHeight(float value);

		int getHeroTile() const;
		void setHeroTile(int value);

		// --- Constructors ---

		/// <summary>
		/// Initializes a walkable world with default walker.
		/// </summary>
		WalkableWorldControl(short worldIndex);

		/// <summary>
		/// Initializes a walkable world with a specified walker.
		/// </summary>
		WalkableWorldControl(short worldIndex, WalkerObject *walker);

		// --- Lifecycle Methods ---

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *time) override;

		// --- Helper Methods ---

		/// <summary>
		/// Calculates which terrain tile is under the mouse cursor by raycasting.
		/// Uses caching when mouse is idle (not holding button) to save CPU.
		/// </summary>
	private:
		void CalculateMouseTilePos();

		/// <summary>
		/// Returns the first <see cref="MonsterObject"/> occupying the given tile, or <c>null</c>.
		/// </summary>
		MonsterObject *FindMonsterAtTile(unsigned char tileX, unsigned char tileY);
	};
}
