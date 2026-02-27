#include "GameSceneObjectEditorController.h"
#include "../GameScene.h"
#include "../../Constants.h"
#include "../../MuGame.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Scenes
{

	GameSceneObjectEditorController::GameSceneObjectEditorController(GameScene *scene, ILogger *logger) : _scene(scene), _logger(logger)
	{
	}

	void GameSceneObjectEditorController::Initialize()
	{
	#if defined(DEBUG)
		if (_blendingEditor == nullptr)
		{
			_blendingEditor = new BlendingEditorControl();
			_scene->getControls()->Add(_blendingEditor);
		}
	#endif
	}

	void GameSceneObjectEditorController::HandleBlendingEditorActivation()
	{
		if (_scene->World == nullptr || _scene->World.Status != GameControlStatus::Ready || !Constants::DRAW_BOUNDING_BOXES)
		{
			return;
		}

		auto hoveredObjects = std::vector<ModelObject*>();
		for (auto obj : *_scene->World.Objects)
		{
			ModelObject *modelObj = dynamic_cast<ModelObject*>(obj);
			if (modelObj != nullptr && modelObj->getIsMouseHover())
			{
				hoveredObjects.push_back(modelObj);
			}
		}

		if (hoveredObjects.empty())
		{
			return;
		}

		if (hoveredObjects.size() == 1)
		{
			ShowBlendingEditor(hoveredObjects[0]);
		}
		else
		{
			ShowObjectSelectionDialog(hoveredObjects);
		}
	}

	void GameSceneObjectEditorController::HandleObjectDeletion()
	{
		if (_scene->World == nullptr || _scene->World.Status != GameControlStatus::Ready || !Constants::DRAW_BOUNDING_BOXES)
		{
			return;
		}

		auto hoveredObjects = std::vector<WorldObject*>();
		for (auto obj : *_scene->World.Objects)
		{
			if (obj->IsMouseHover)
			{
				hoveredObjects.push_back(obj);
			}
		}

		if (hoveredObjects.empty())
		{
			return;
		}

		if (hoveredObjects.size() == 1)
		{
			DeleteObject(hoveredObjects[0]);
		}
		else
		{
			ShowObjectSelectionDialogForDeletion(hoveredObjects);
		}
	}

	void GameSceneObjectEditorController::ShowBlendingEditor(ModelObject *targetObject)
	{
		if (_blendingEditor == nullptr)
		{
			return;
		}

		_blendingEditor->ShowForObject(targetObject);
		_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Opening blending editor for {0}", targetObject->GetType()->Name));
	}

	void GameSceneObjectEditorController::ShowObjectSelectionDialog(std::vector<ModelObject*> &objects)
	{
		if (_blendingObjectSelectionDialog != nullptr)
		{
			_scene->getControls()->Remove(_blendingObjectSelectionDialog);
			_blendingObjectSelectionDialog = nullptr;
		}

		_blendingObjectSelectionDialog = new ObjectSelectionDialog(objects.Cast<WorldObject*>().ToList());
		_blendingObjectSelectionDialog->ObjectSelected->addListener(L"OnObjectSelectedForEditing", [&] (WorldObject* obj) {OnObjectSelectedForEditing(obj);});
		_scene->getControls()->Add(_blendingObjectSelectionDialog);

		auto mousePos = MuGame::getInstance()->getUiMouseState()->Position;
		_blendingObjectSelectionDialog->ShowAt(mousePos->X + 10, mousePos->Y + 10);

		_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Showing selection dialog for {0} objects", objects.size()));
	}

	void GameSceneObjectEditorController::OnObjectSelectedForEditing(WorldObject *selectedObject)
	{
		ModelObject *modelObj = dynamic_cast<ModelObject*>(selectedObject);
		if (modelObj != nullptr)
		{
			ShowBlendingEditor(modelObj);
		}

		if (_blendingObjectSelectionDialog != nullptr)
		{
			_scene->getControls()->Remove(_blendingObjectSelectionDialog);
			_blendingObjectSelectionDialog = nullptr;
		}
	}

	void GameSceneObjectEditorController::DeleteObject(WorldObject *targetObject)
	{
		if (targetObject == nullptr)
		{
			return;
		}

		_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Deleting object: {0} (ID: {1})", targetObject->GetType()->Name, targetObject->NetworkId));

		_scene->World.RemoveObject(targetObject);
		delete targetObject;
	}

	void GameSceneObjectEditorController::ShowObjectSelectionDialogForDeletion(std::vector<WorldObject*> &objects)
	{
		if (_deletionObjectSelectionDialog != nullptr)
		{
			_scene->getControls()->Remove(_deletionObjectSelectionDialog);
			_deletionObjectSelectionDialog = nullptr;
		}

		_deletionObjectSelectionDialog = new ObjectSelectionDialog(objects);
		_deletionObjectSelectionDialog->ObjectSelected->addListener(L"OnObjectSelectedForDeletion", [&] (WorldObject* obj) {OnObjectSelectedForDeletion(obj);});
		_scene->getControls()->Add(_deletionObjectSelectionDialog);

		auto mousePos = MuGame::getInstance()->getUiMouseState()->Position;
		_deletionObjectSelectionDialog->ShowAt(mousePos->X + 10, mousePos->Y + 10);

		_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Showing deletion selection dialog for {0} objects", objects.size()));
	}

	void GameSceneObjectEditorController::OnObjectSelectedForDeletion(WorldObject *selectedObject)
	{
		DeleteObject(selectedObject);

		if (_deletionObjectSelectionDialog != nullptr)
		{
			_scene->getControls()->Remove(_deletionObjectSelectionDialog);
			_deletionObjectSelectionDialog = nullptr;
		}
	}
}
