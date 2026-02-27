#pragma once

#include "../EffectObject.h"
#include <string>
#include <cmath>
#include "stringhelper.h"
#include "stringbuilder.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WalkerObject; }

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Models;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Simple chat bubble displayed above a player for a short time.
	/// </summary>
	class ChatBubbleObject : public EffectObject
	{
	private:
		static constexpr float DefaultLifetime = 5.0f;
		static constexpr float OffsetZ = 60.0f;
		static constexpr int PixelGap = 8;
		static constexpr int MaxBubbleWidth = 200;

		std::wstring _text;
		const std::wstring _playerName;
		const unsigned short _targetId;
		float _lifetime = 0;
		float _originalLifetime = 0;

		LabelControl *_nameLabel;
		LabelControl *_textLabel;
		SpriteFont *_font;
		float _elapsed = 0;

		/// <summary>
		/// Creates a new chat bubble.
		/// </summary>
		/// <param name="text">Message text to display.</param>
		/// <param name="targetId">Network id of the player.</param>
		/// <param name="playerName">Name of the player.</param>
		/// <param name="lifetime">Optional lifetime in seconds.</param>
	public:
		ChatBubbleObject(const std::wstring &text, unsigned short targetId, const std::wstring &playerName, float lifetime = DefaultLifetime);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		WalkerObject *ResolveTarget();

		void UpdateLabelPosition(WalkerObject *target);

		Vector2 *MeasureLabelSize(LabelControl *label);

		std::wstring WrapText(const std::wstring &rawText, float fontSize, int maxWidth);

	public:
		void AppendMessage(const std::wstring &newMessage);

		unsigned short getTargetId() const;

		virtual ~ChatBubbleObject();
	};
}
