#pragma once

#include <vector>
#include <mutex>

// File: Client.Main/Content/PlayerIdlePoseProvider.cs
using namespace Client::Data::BMD;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Content
{
	/// <summary>
	/// Provides bone transformation matrices from Player.bmd's idle animation.
	/// Used to render inventory items with the same bone poses as they would appear on the player.
	/// </summary>
	class PlayerIdlePoseProvider final
	{
		// Cached bone matrices for idle pose
	private:
		static std::vector<Matrix*> _idleBoneMatrices;
		static bool _isLoaded;
		static bool _isLoading;
		static std::mutex _loadLock;

		// Idle action index (PlayerAction.PlayerStopMale = 0)
		static constexpr int IdleActionIndex = 0;
		static constexpr int IdleFrame = 0;

		/// <summary>
		/// Ensures the idle pose data is loaded. Call this at game startup.
		/// </summary>
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public static async Task EnsureLoadedAsync()
		static Task *EnsureLoadedAsync();

		/// <summary>
		/// Gets the bone transformation matrices from player's idle pose.
		/// Returns null if not loaded.
		/// </summary>
		static std::vector<Matrix*> GetIdleBoneMatrices();

		/// <summary>
		/// Checks if the provider has loaded data.
		/// </summary>
		static bool getIsLoaded();

		/// <summary>
		/// Builds bone matrices for a specific animation frame.
		/// </summary>
	private:
		static std::vector<Matrix*> BuildIdlePoseBoneMatrices(BMD *bmd, int actionIndex, int frame);

		static Vector3 *ToXna(System::Numerics::Vector3 v);
		static Quaternion *ToXna(System::Numerics::Quaternion q);
	};
}
