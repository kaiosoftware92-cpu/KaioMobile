#pragma once

#include "../UIControl.h"
#include <string>
#include <vector>
#include <cmath>
#include <any>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Objects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game
{
	/// <summary>
	/// In-game editor for adjusting blending properties of ModelObjects.
	/// Allows changing blend states per mesh for debugging/rendering purposes.
	/// </summary>
	class BlendingEditorControl : public UIControl
	{
	private:
		static ILogger *const _logger;

		ModelObject *_targetObject;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<ButtonControl> _meshButtons = new();
		std::vector<ButtonControl*> _meshButtons = std::vector<ButtonControl*>();
		LabelControl *const _titleLabel;
		ButtonControl *const _closeButton;

	public:
		TangibleEvent<System.Action<ModelObject>> *ObjectChanged = new TangibleEvent<System.Action<ModelObject>>();

		virtual ~BlendingEditorControl()
		{
			delete _targetObject;
			delete _titleLabel;
			delete _closeButton;
		}

		BlendingEditorControl();

		/// <summary>
		/// Shows the blending editor for the specified ModelObject.
		/// </summary>
		void ShowForObject(ModelObject *targetObject);

	private:
		ButtonControl *CreateMeshButton(int meshIndex, int yOffset);

		void ShowBlendStateSelector(int meshIndex, ButtonControl *meshButton);

		void OnBlendStateSelected(int meshIndex, BlendState *newBlendState);

		std::wstring GetBlendStateName(BlendState *blendState);

	public:
		void Hide();

		/// <summary>
		/// Simple popup for selecting blend states.
		/// </summary>
	private:
		class BlendStateSelectorPopup : public UIControl
		{
		private:
			const int _meshIndex;
			ButtonControl *const _triggerButton;

		public:
			TangibleEvent<System.Action<int, BlendState>> *BlendStateSelected = new TangibleEvent<System.Action<int, BlendState>>();

			virtual ~BlendStateSelectorPopup()
			{
				delete _triggerButton;
			}

			BlendStateSelectorPopup(int meshIndex, ButtonControl *triggerButton);

		private:
			void CreateBlendStateButtons();

		public:
			void ShowAt(int x, int y);
		};
	};
}
