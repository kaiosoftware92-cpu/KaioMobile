#pragma once

namespace Client::Main::Models
{
	enum class GameControlStatus
	{
		NonInitialized,
		Initializing,
		Ready,
		Error,
		Disposed
	};
}
