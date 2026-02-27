#include "ItemModelObject.h"
#include "../../Models/GameControlStatus.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Player
{

ILogger<ItemModelObject*> *const ItemModelObject::_logger = getAppLoggerFactory() == nullptr ? nullptr : getAppLoggerFactory()->CreateLogger<ItemModelObject*>();

	ItemModelObject::ItemModelObject(ItemDefinition *definition) : _definition(definition)
	{

		// Default settings for objects in inventory
		setLinkParentAnimation(false);
		setIsTransparent(false);
	}

	Task *ItemModelObject::Load()
	{
		// --- Data validation ------------------------------------------------
		if (_definition == nullptr)
		{
			_logger == nullptr ? nullptr : _logger->LogWarning(L"[ITEM] No definition - Load interrupted.");
			setStatus(Models::GameControlStatus::Error);
			return Task::CompletedTask;
		}

		if (StringHelper::isEmptyOrWhiteSpace(_definition->getTexturePath()))
		{
			_logger == nullptr ? nullptr : _logger->LogWarning(L"[ITEM] \"{Name}\" ({Id}) has no TexturePath set.", _definition->getName(), _definition->getId());

			setStatus(Models::GameControlStatus::Error);
			return Task::CompletedTask;
		}

		// --- Model loading + GPU resources ----------------------------------
		try
		{
			// 1) I/O - in the same thread (no risk of GPU collision)
			auto bmd = BMDLoader::getInstance()->Prepare(_definition->getTexturePath())->GetAwaiter().GetResult();

			if (bmd == nullptr)
			{
				_logger == nullptr ? nullptr : _logger->LogError(L"[ITEM] BMD not found \"{Path}\".", _definition->getTexturePath());

				setStatus(Models::GameControlStatus::Error);
				return Task::CompletedTask;
			}

			setModel(bmd);

			// 2) GPU - must be called in thread with GraphicsDevice
			ModelObject::LoadContent()->GetAwaiter().GetResult();

			setStatus(Models::GameControlStatus::Ready);
			_logger == nullptr ? nullptr : _logger->LogDebug(L"[ITEM] \"{Name}\" ({Id}) loaded OK.", _definition->getName(), _definition->getId());
		}
		catch (const std::runtime_error &ex)
		{
			_logger == nullptr ? nullptr : (_logger->LogError(ex, L"[ITEM] Error while loading \"{Name}\" ({Id}).", _definition == nullptr ? nullptr : _definition->getName(), _definition == nullptr ? nullptr : _definition->getId()));

			setStatus(Models::GameControlStatus::Error);
		}

		return Task::CompletedTask;
	}

	void ItemModelObject::Update(GameTime *gameTime)
	{
		// Gentle rotation for "rotating diamond" effect
		Vector3 tempVar(getAngle()->X, getAngle()->Y + 0.01f, getAngle()->Z);
		setAngle(&tempVar);

		ModelObject::Update(gameTime);
	}
}
