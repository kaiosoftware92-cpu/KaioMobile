#pragma once

#include "../UIControl.h"
#include <vector>
#include <cmath>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;
using namespace Client::Main::Objects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game
{
	/// <summary>
	/// Dialog for selecting which object to edit/delete when multiple objects are hovered.
	/// </summary>
	class ObjectSelectionDialog : public UIControl
	{
	private:
		static ILogger *const _logger;

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<WorldObject> _objects;
		std::vector<WorldObject*> _objects;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<ButtonControl> _objectButtons = new();
		std::vector<ButtonControl*> _objectButtons = std::vector<ButtonControl*>();
		LabelControl *const _titleLabel;
		ButtonControl *const _closeButton;

	public:
		TangibleEvent<System.Action<WorldObject>> *ObjectSelected = new TangibleEvent<System.Action<WorldObject>>();

		virtual ~ObjectSelectionDialog()
		{
			delete _titleLabel;
			delete _closeButton;
		}

		ObjectSelectionDialog(std::vector<WorldObject*> &objects);

	private:
		void CreateObjectButtons();

	public:
		void ShowAt(int x, int y);

		void Hide();
	};
}
