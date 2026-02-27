#pragma once

#include <vector>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class GameScene; }

using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Scenes
{
	class GameSceneObjectEditorController final
	{
	private:
		GameScene *const _scene;
		ILogger *const _logger;
		BlendingEditorControl *_blendingEditor;
		ObjectSelectionDialog *_blendingObjectSelectionDialog;
		ObjectSelectionDialog *_deletionObjectSelectionDialog;

	public:
		virtual ~GameSceneObjectEditorController()
		{
			delete _scene;
			delete _logger;
			delete _blendingEditor;
			delete _blendingObjectSelectionDialog;
			delete _deletionObjectSelectionDialog;
		}

		GameSceneObjectEditorController(GameScene *scene, ILogger *logger);

		void Initialize();

		void HandleBlendingEditorActivation();

		void HandleObjectDeletion();

	private:
		void ShowBlendingEditor(ModelObject *targetObject);

		void ShowObjectSelectionDialog(std::vector<ModelObject*> &objects);

		void OnObjectSelectedForEditing(WorldObject *selectedObject);

		void DeleteObject(WorldObject *targetObject);

		void ShowObjectSelectionDialogForDeletion(std::vector<WorldObject*> &objects);

		void OnObjectSelectedForDeletion(WorldObject *selectedObject);
	};
}
