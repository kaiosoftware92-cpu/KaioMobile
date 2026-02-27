//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "CharacterSelectionController.h"
#include "../../Core/Utilities/AppearanceConfig.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Scenes::SelectCharacter
{

	IReadOnlyList<PlayerObject*> *CharacterSelectionController::getCharacters() const
	{
		return _characters;
	}

	IReadOnlyDictionary<PlayerObject*, LabelControl*> *CharacterSelectionController::getLabels() const
	{
		return _labels;
	}

	int CharacterSelectionController::getActiveIndex() const
	{
		return _activeIndex;
	}

	PlayerObject *CharacterSelectionController::getActiveCharacter() const
	{
		return _activeIndex >= 0 && _activeIndex < _characters.size() ? _characters[_activeIndex] : nullptr;
	}

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public CharacterSelectionController(ILogger<CharacterSelectionController> logger)
	CharacterSelectionController::CharacterSelectionController(ILogger<CharacterSelectionController*> *logger) : _logger((logger != nullptr) ? logger : throw std::invalid_argument("logger"))
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task CreateCharactersAsync(List<(string Name, CharacterClassNumber Class, ushort Level, byte[] Appearance)> characterInfos, WorldControl world, GameControl scene, Vector3 displayPosition, Vector3 displayAngle)
	Task *CharacterSelectionController::CreateCharactersAsync(std::vector<(std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)*> &characterInfos, WorldControl *world, GameControl *scene, Vector3 *displayPosition, Vector3 *displayAngle)
	{
		_logger->LogInformation(L"Creating {Count} character objects...", characterInfos.size());

		// Dispose old objects
		DisposeCharacters(world, scene);

		_characterInfos.clear();
		_characterInfos.insert(_characterInfos.end(), characterInfos.begin(), characterInfos.end());
		_activeIndex = -1;

		if (characterInfos.empty())
		{
			_logger->LogInformation(L"No characters provided for selection.");
			return;
		}

		auto loading = std::vector<Task*>(characterInfos.size());

		for (auto : characterInfos)
		{
			auto player = new PlayerObject(AppearanceData(appearanceBytes))
			{
				Name = name, CharacterClass = cls, Position = displayPosition, Angle = displayAngle, Interactive = false, World = world, CurrentAction = PlayerAction::PlayerStopMale, Hidden = true,
			};

			player->Click->addListener(L"OnPlayerClick", [&] (std::any sender, System::EventArgs e) {OnPlayerClick(sender, e);});

			_characters.push_back(player);
			world->getObjects()->Add(player);
			loading.push_back(player->Load());

			auto label = new LabelControl();
			label->setText(StringHelper::formatSimple(L"Lv.{0}  {1}", lvl, name));
			label->setFontSize(14);
			label->setTextColor(Color::White);
			label->setHasShadow(true);
			label->setShadowColor(Color::Black * 0.8f);
			Vector2 tempVar(1, 1);
			label->setShadowOffset(&tempVar);
			label->setUseManualPosition(true);
			label->setVisible(false);

			_labels.emplace(player, label);
			scene->getControls()->Add(label);
			label->BringToFront();

//C# TO C++ CONVERTER TODO TASK: A 'delete label' statement was not added since label was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete player' statement was not added since player was passed to a method or constructor. Handle memory management manually.
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await Task::WhenAll(loading);

		// Note: Cursor.BringToFront() is handled by the scene after creation

		_logger->LogInformation(L"Finished creating and loading character objects and labels.");

		if (_characters.size() > 0)
		{
			SetActiveCharacter(0);
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task CreateCharactersAsync(List<(string Name, PlayerClass Class, ushort Level, AppearanceConfig Appearance)> characters, WorldControl world, GameControl scene, Vector3 displayPosition, Vector3 displayAngle)
	Task *CharacterSelectionController::CreateCharactersAsync(std::vector<(std::wstring Name, PlayerClass Class, unsigned short Level, AppearanceConfig Appearance)*> &characters, WorldControl *world, GameControl *scene, Vector3 *displayPosition, Vector3 *displayAngle)
	{
		_logger->LogInformation(L"Creating {Count} character objects (AppearanceConfig version)...", characters.size());

		// Dispose old objects
		DisposeCharacters(world, scene);

		_characterInfos.clear();
		auto converted = characters.Select([&] (std::any p)
		{
			(p->Name, static_cast<CharacterClassNumber*>(p::Class), p::Level, Array::Empty<unsigned char>());
		});
		_characterInfos.insert(_characterInfos.end(), converted->begin(), converted->end());
		_activeIndex = -1;

		if (characters.empty())
		{
			_logger->LogInformation(L"No characters provided for selection.");
			return;
		}

		for (auto : characters)
		{
			auto player = new PlayerObject(AppearanceData())
			{
				Name = name, CharacterClass = CharacterClassNumber::DarkWizard, Position = displayPosition, Angle = displayAngle, Interactive = false, World = world, CurrentAction = PlayerAction::PlayerStopMale, Hidden = true
			};

			player->Click->addListener(L"OnPlayerClick", [&] (std::any sender, System::EventArgs e) {OnPlayerClick(sender, e);});

			_characters.push_back(player);
			world->getObjects()->Add(player);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await player->Load(appearanceConfig::PlayerClass);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await player->UpdateEquipmentAppearanceFromConfig(appearanceConfig);

			auto label = new LabelControl();
			label->setText(StringHelper::formatSimple(L"Lv.{0}  {1}", lvl, name));
			label->setFontSize(14);
			label->setTextColor(Color::White);
			label->setHasShadow(true);
			label->setShadowColor(Color::Black * 0.8f);
			Vector2 tempVar(1, 1);
			label->setShadowOffset(&tempVar);
			label->setUseManualPosition(true);
			label->setVisible(false);

			_labels.emplace(player, label);
			scene->getControls()->Add(label);
			label->BringToFront();

//C# TO C++ CONVERTER TODO TASK: A 'delete label' statement was not added since label was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete player' statement was not added since player was passed to a method or constructor. Handle memory management manually.
		}

		_logger->LogInformation(L"Finished creating and loading character objects and labels.");

		if (_characters.size() > 0)
		{
			SetActiveCharacter(0);
		}
	}

	void CharacterSelectionController::SetActiveCharacter(int index)
	{
		if (_characters.empty())
		{
			_activeIndex = -1;
			return;
		}

		if (index < 0 || index >= _characters.size())
		{
			_logger->LogWarning(L"Attempted to activate character at invalid index {Index}", index);
			return;
		}

		if (_activeIndex == index)
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
