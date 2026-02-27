#pragma once

#include "MessageType.h"
#include <string>
#include "stringhelper.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Models
{
	class ChatMessage
	{
	private:
		std::wstring SenderID;
		std::wstring Text;
		MessageType Type = static_cast<MessageType>(0);
		DateTime Timestamp;
		std::wstring DisplayText;

	public:
		std::wstring getSenderID() const;
		std::wstring getText() const;
		MessageType getType() const;
		DateTime getTimestamp() const;

		std::wstring getDisplayText() const;
		void setDisplayText(const std::wstring &value);

		ChatMessage(const std::wstring &senderId, const std::wstring &text, MessageType type);

		void UpdateDisplayText();

		Vector2 *Measure(SpriteFont *font, float scale);
	};

	class ChatMessageEventArgs : public EventArgs
	{
	private:
		std::wstring Message;
		std::wstring Receiver;
		Client::Main::Models::MessageType MessageType = static_cast<Client::Main::Models::MessageType>(0);

	public:
		std::wstring getMessage() const;
		std::wstring getReceiver() const;
		Client::Main::Models::MessageType getMessageType() const;

		ChatMessageEventArgs(const std::wstring &message, Client::Main::Models::MessageType type, const std::wstring &receiver = L"");
	};
}
