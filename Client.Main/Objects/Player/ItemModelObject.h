#pragma once

#include "../Client.Main.Objects.ModelObject.h"
#include <stdexcept>
#include "stringhelper.h"

// <file path="Client.Main/Objects/Player/ItemModelObject.cs">
using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Player
{
	/// <summary>
	/// 3-D visualization of an item in the inventory window.
	/// Everything loaded synchronously in the game thread,
	/// with extensive logging of progress and errors.
	/// </summary>
	class ItemModelObject : public ModelObject
	{
	private:
		ItemDefinition *const _definition;
		static ILogger<ItemModelObject*> *const _logger;

	public:
		virtual ~ItemModelObject()
		{
			delete _definition;
		}

		ItemModelObject(ItemDefinition *definition);

		/// <summary>
		/// Loads the model:
		/// 1) I/O (reading *.bmd* from disk),
		/// 2) creating GPU resources (main thread).
		/// </summary>
		Task *Load() override;

		void Update(GameTime *gameTime) override;
	};
}
