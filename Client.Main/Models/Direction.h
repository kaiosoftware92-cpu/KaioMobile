#pragma once

#include <vector>
#include <cmath>

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Models
{
	enum class Direction
	{
		West = 0,
		SouthWest = 1,
		South = 2,
		SouthEast = 3,
		East = 4,
		NorthEast = 5,
		North = 6,
		NorthWest = 7
	};

	class DirectionExtensions final
	{
	public:
		static Vector3 *ToAngle(Direction direction);

		static Direction FromAngle(float angleRadians);

		/// <summary>
		/// Maps a given angle (in radians) to the nearest Direction value.
		/// </summary>
		/// <param name="angle">Rotation angle in radians.</param>
		/// <returns>Nearest Direction enum value.</returns>
		static Direction GetDirectionFromAngle(float angle);

		/// <summary>
		/// Calculates the game direction from a 'from' tile to a 'to' tile.
		/// </summary>
		/// <param name="fromTile">The starting tile position.</param>
		/// <param name="toTile">The target tile position.</param>
		/// <returns>The Direction enum value.</returns>
		static Direction GetDirectionFromTileDifference(Vector2 *fromTile, Vector2 *toTile);

		/// <summary>
		/// Determines the Direction enum based on a movement delta (targetTile - currentTile).
		/// This logic mirrors WalkerObject.OnLocationChanged's implicit mapping.
		/// Assumes standard tile map coordinates: +X is East (right), +Y is South (down).
		/// </summary>
		/// <param name="dx">Change in X tile coordinate (target.X - player.X).</param>
		/// <param name="dy">Change in Y tile coordinate (target.Y - player.Y).</param>
		/// <returns>The Direction enum value for visual facing.</returns>
		static Direction GetDirectionFromMovementDelta(int dx, int dy);
	};
}
