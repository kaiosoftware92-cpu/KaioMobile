#pragma once

#include <cctype>
#include <any>
#include "stringbuilder.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MuAndroid { class TextInputEventArgs; }

using namespace Client::Main::Controls::UI;
using namespace Microsoft::CodeAnalysis;
using namespace Microsoft::Xna::Framework::Input;

namespace MuAndroid
{
	class AndroidTextFieldControl : public TextFieldControl
	{
	public:
		void OnFocus() override;

		void OnBlur() override;

	private:
		void OnTextInput(std::any sender, TextInputEventArgs *e);
	};
}
