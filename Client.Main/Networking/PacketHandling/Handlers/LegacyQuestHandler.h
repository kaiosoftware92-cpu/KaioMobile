#pragma once

#include "IGamePacketHandler.h"
#include <string>
#include <vector>
#include <stdexcept>
#include <functional>
#include <optional>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::Game::Quest { class QuestData; }
namespace Client::Main::Controls::UI::Game::Quest { class QuestItem; }

using namespace Client::Main;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game::Quest;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Networking::Services;
using namespace Client::Main::Scenes;
using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Networking::PacketHandling::Handlers
{
	/// <summary>
	/// Handles legacy quest packets (A1/A2/A3/A4) which include classic class-change quests (Sebina/Marlon/Devin).
	/// </summary>
	class LegacyQuestHandler : public IGamePacketHandler
	{
	private:
		ILogger<LegacyQuestHandler*> *const _logger;
		CharacterState *const _characterState;
		CharacterService *const _characterService;

	public:
		virtual ~LegacyQuestHandler()
		{
			delete _logger;
			delete _characterState;
			delete _characterService;
		}

		LegacyQuestHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, CharacterService *characterService);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xA1, PacketRouter.NoSubCode)] public Task HandleLegacyQuestStateDialogAsync(Memory<byte> packet)
		Task *HandleLegacyQuestStateDialogAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xA2, PacketRouter.NoSubCode)] public Task HandleLegacySetQuestStateResponseAsync(Memory<byte> packet)
		Task *HandleLegacySetQuestStateResponseAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xA3, PacketRouter.NoSubCode)] public Task HandleLegacyQuestRewardAsync(Memory<byte> packet)
		Task *HandleLegacyQuestRewardAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0xA4, 0x00)] public Task HandleLegacyQuestMonsterKillInfoAsync(Memory<byte> packet)
		Task *HandleLegacyQuestMonsterKillInfoAsync(Memory<unsigned char> *packet);

	private:
		static QuestDialogControl::QuestData *BuildQuestData(unsigned char questIndex, LegacyQuestState *state, CharacterState *characterState, const std::wstring &blockReason);

//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
//		private static string GetQuestTitle(byte questIndex) => questIndex switch
//		{
//			0 => "Sebina: Scroll of Emperor",
//			1 => "Sebina: Three Treasures of Mu",
//			2 => "Marlon: Ring of Glory",
//			3 => "Marlon: Dark Stone",
//			4 => "Devin: Certificate of Strength",
//			5 => "Devin: Infiltration of Barracks of Balgass",
//			6 => "Devin: Into The Darkness (Balgass Refuge)",
//			_ => $"Legacy Quest #{questIndex}"
//		};

//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
//		private static string GetQuestDescription(byte questIndex) => questIndex switch
//		{
//			0 =>
//				"Pay Zen to hear the story, then hunt and find the Scroll of Emperor.\\n" +
//				"Bring it back to Sebina to proceed.",
//			1 =>
//				"Pay Zen to receive the task.\\n" +
//				"Find the appropriate treasure for your class and return to Sebina.\\n" +
//				"Reward: class change (1st -> 2nd).",
//			2 =>
//				"Pay Zen to accept the quest.\\n" +
//				"Find the Ring of Glory and return to Marlon.",
//			3 =>
//				"After completing the Ring of Glory quest, find the Dark Stone and return to Marlon.\\n" +
//				"Reward: combo skill (for eligible classes).",
//			4 =>
//				"Bring the required items to Priest Devin and pay Zen to proceed.",
//			5 =>
//				"Enter the Barracks of Balgass and defeat the required monsters.\\n" +
//				"Reward: additional stat points.",
//			6 =>
//				"Enter the Refuge of Balgass and defeat the Dark Elf (Hero).\\n" +
//				"Reward: class change (2nd -> 3rd) + additional stat points.",
//			_ => "No description for this quest in this client."
//		};

//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
//		private static string GetNpcName(byte questIndex) => questIndex switch
//		{
//			0 or 1 => "Priestess Sevina",
//			2 or 3 => "Marlon",
//			4 or 5 or 6 => "Priest Devin",
//			_ => "Unknown NPC"
//		};

		/// <summary>
		/// Gets the required quest items for a specific quest, based on character class.
		/// These are classic MU Season 6 quest items.
		/// </summary>
		static std::vector<QuestDialogControl::QuestItem*> GetQuestItems(unsigned char questIndex, CharacterState *characterState);

		static QuestDialogControl::QuestItem *CreateQuestItem(int requiredCount, unsigned char fallbackGroup, short fallbackId, std::vector<std::wstring> &candidateNames);

		/// <summary>
		/// Gets the class-specific treasure item for the Sebina quest (quest 1).
		/// </summary>
		static QuestDialogControl::QuestItem *GetClassSpecificTreasure(CharacterState *characterState);

		/// <summary>
		/// Counts how many items of a specific type are in the character's inventory.
		/// </summary>
		static int CountItemsInInventory(CharacterState *characterState, unsigned char group, short id);

		/// <summary>
		/// Checks all requirements including level, zen, prerequisite quest, and required items (only for Active quests).
		/// For Inactive quests, only check prerequisites (level/zen/prerequisite quest), not items.
		/// For Active quests, also check required items.
		/// </summary>
		static bool CheckAllRequirements(unsigned char questIndex, CharacterState *characterState, std::wstring &blockReason);

//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
//		private static string FormatState(LegacyQuestState state) => state switch
//		{
//			LegacyQuestState.Inactive => "Inactive",
//			LegacyQuestState.Active => "In progress",
//			LegacyQuestState.Complete => "Completed",
//			LegacyQuestState.Undefined => "Unavailable",
//			_ => state.ToString()
//		};

		static bool CheckRequirements(unsigned char questIndex, CharacterState *characterState, std::wstring &error);

		static bool TryGetRequirements(unsigned char questIndex, unsigned short &minLevel, unsigned int &minZen, std::optional<unsigned char> &prerequisiteQuestIndex, LegacyQuestState *&prerequisiteState);

		static std::wstring FormatZen(unsigned int zen);

		void AttachNpcCloseOnQuestDialogClosed(QuestDialogControl *dialog, std::function<bool()> shouldSendCloseNpc);
	};
}
