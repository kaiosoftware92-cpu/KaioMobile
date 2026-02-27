#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <any>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class AppearanceConfig;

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
	class CharacterSelectionController
	{
		// === Private state ===
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<PlayerObject> _characters = new();
		std::vector<PlayerObject*> _characters = std::vector<PlayerObject*>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<(string Name, CharacterClassNumber Class, ushort Level, byte[] Appearance)> _characterInfos = new();
		std::vector<(std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)*> _characterInfos = std::vector<(std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)*>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<PlayerObject, LabelControl> _labels = new();
		std::unordered_map<PlayerObject*, LabelControl*> _labels = std::unordered_map<PlayerObject*, LabelControl*>();
		ILogger<CharacterSelectionController*> *const _logger;
		int _activeIndex = -1;

		// Double-click detection
		DateTime _lastClickTime = DateTime::MinValue;
		std::wstring _lastClickedCharacter;
		static constexpr double DoubleClickThresholdMs = 500;

		// Random emote
		Random *const _random = new Random();

		// === Public data (read-only) ===
	public:
		IReadOnlyList<PlayerObject*> *getCharacters() const;
		IReadOnlyDictionary<PlayerObject*, LabelControl*> *getLabels() const;

		// === State ===
		int getActiveIndex() const;
		PlayerObject *getActiveCharacter() const;

		// === Events ===
		TangibleEvent<EventHandler<string>> *CharacterClicked = new TangibleEvent<EventHandler<string>>();
		TangibleEvent<EventHandler<string>> *CharacterDoubleClicked = new TangibleEvent<EventHandler<string>>();

		// === Constructor ===
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public CharacterSelectionController(ILogger<CharacterSelectionController> logger)
		CharacterSelectionController(ILogger<CharacterSelectionController*> *logger);

		// === Character Creation ===
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task CreateCharactersAsync(List<(string Name, CharacterClassNumber Class, ushort Level, byte[] Appearance)> characterInfos, WorldControl world, GameControl scene, Vector3 displayPosition, Vector3 displayAngle)
		Task *CreateCharactersAsync(std::vector<(std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)*> &characterInfos, WorldControl *world, GameControl *scene, Vector3 *displayPosition, Vector3 *displayAngle);

		// Overload for TestAnimationScene compatibility (uses PlayerClass and AppearanceConfig)
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task CreateCharactersAsync(List<(string Name, PlayerClass Class, ushort Level, AppearanceConfig Appearance)> characters, WorldControl world, GameControl scene, Vector3 displayPosition, Vector3 displayAngle)
		Task *CreateCharactersAsync(std::vector<(std::wstring Name, PlayerClass Class, unsigned short Level, AppearanceConfig Appearance)*> &characters, WorldControl *world, GameControl *scene, Vector3 *displayPosition, Vector3 *displayAngle);

		// === Active Character Management ===
		void SetActiveCharacter(int index);

		// === Emote Animations ===
	private:
		void PlayRandomEmote(PlayerObject *player);

	public:
		void PlayEmoteAnimation(PlayerAction action);

		// === Click Handling ===
	private:
		void OnPlayerClick(std::any sender, EventArgs *e);

		// === Cleanup ===
		void DisposeCharacters(WorldControl *world, GameControl *scene);

	public:
		~CharacterSelectionController();
	};
}
