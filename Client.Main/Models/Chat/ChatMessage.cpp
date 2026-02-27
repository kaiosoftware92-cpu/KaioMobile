#include "ChatMessage.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Models
{

	std::wstring ChatMessage::getSenderID() const
	{
		return SenderID;
	}

	std::wstring ChatMessage::getText() const
	{
		return Text;
	}

	MessageType ChatMessage::getType() const
	{
		return Type;
	}

	DateTime ChatMessage::getTimestamp() const
	{
		return Timestamp;
	}

	std::wstring ChatMessage::getDisplayText() const
	{
		return DisplayText;
	}

	void ChatMessage::setDisplayText(const std::wstring &value)
	{
		DisplayText = value;
	}

	ChatMessage::ChatMessage(const std::wstring &senderId, const std::wstring &text, MessageType type)
	{
		SenderID = (senderId != nullptr) ? senderId : L"";
		Text = (text != nullptr) ? text : L"";
		Type = type;
		Timestamp = DateTime::UtcNow;
		UpdateDisplayText();
	}

	void ChatMessage::UpdateDisplayText()
	{
		if (!getSenderID().empty())
		{
			setDisplayText(StringHelper::formatSimple(L"{0} : {1}", getSenderID(), getText()));
		}
		else
		{
			setDisplayText(getText());
		}
	}

	Vector2 *ChatMessage::Measure(SpriteFont *font, float scale)
	{
		if (font != nullptr && !getDisplayText().empty())
		{
			return font->MeasureString(getDisplayText()) * scale;
		}
		return Vector2::Zero;
	}

	std::wstring ChatMessageEventArgs::getMessage() const
	{
		return Message;
	}

	std::wstring ChatMessageEventArgs::getReceiver() const
	{
		return Receiver;
	}

	Client::Main::Models::MessageType ChatMessageEventArgs::getMessageType() const
	{
		return MessageType;
	}

	ChatMessageEventArgs::ChatMessageEventArgs(const std::wstring &message, Client::Main::Models::MessageType type, const std::wstring &receiver)
	{
		Message = message;
		MessageType = type;
		Receiver = receiver;
	}
}
