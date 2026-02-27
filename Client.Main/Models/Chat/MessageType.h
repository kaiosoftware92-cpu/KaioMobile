#pragma once

namespace Client::Main::Models
{
	enum class MessageType
	{
		All = 0,
		Chat,
		Whisper,
		System,
		Error,
		Party,
		Guild,
		Union,
		Gens,
		GM,

		Info,

		Unknown = -1
	};
}
