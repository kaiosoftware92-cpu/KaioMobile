#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <unordered_set>
#include <vector>
#include <stdexcept>
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class InventoryItem;

using namespace Client::Data;
using namespace Client::Main;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Core::Utilities
{
	enum class MixInventoryType
	{
		GoblinNormal = 0,
		GoblinChaosItem = 1,
		GoblinAdd380 = 2,
		CastleSenior = 3,
		Trainer = 4,
		Osbourne = 5,
		Jerridon = 6,
		Elpis = 7,
		ChaosCard = 8,
		CherryBlossom = 9,
		ExtractSeed = 10,
		SeedSphere = 11,
		AttachSocket = 12,
		DetachSocket = 13
	};

	enum class MixRateOp
	{
		Number = 0,
		Add = 1,
		Sub = 2,
		Mul = 3,
		Div = 4,
		Lp = 5,
		Rp = 6,
		Int = 7,

		MaxRate = 32,
		Item = 33,
		Wing = 34,
		Excellent = 35,
		Equip = 36,
		Set = 37,
		Level1 = 38,
		NonJewelItem = 39,

		LuckOpt = 64
	};

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [Flags] public enum MixSpecialItem
	enum class MixSpecialItem
	{
		None = 0,
		Excellent = 1,
		Add380Item = 2,
		SetItem = 4,
		Harmony = 8,
		SocketItem = 16
	};

public:
	readonly record struct MixRateToken(MixRateOp Op, float Value);

	readonly record struct MixRecipeItem(short TypeMin, short TypeMax, int LevelMin, int LevelMax, int OptionMin, int OptionMax, int DurabilityMin, int DurabilityMax, int CountMin, int CountMax, MixSpecialItem SpecialItem);

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public int MixIndex
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public int MixId
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public int[] NameTextKeys
//		{
//			get;
//			init;
//		} = new int[3];
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public int[] DescTextKeys
//		{
//			get;
//			init;
//		} = new int[3];
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public int[] AdviceTextKeys
//		{
//			get;
//			init;
//		} = new int[3];
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public int Width
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public int Height
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public int RequiredLevel
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public char RequiredZenType
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public uint RequiredZen
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public int NumRateData
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public MixRateToken[] RateTokens
//		{
//			get;
//			init;
//		} = new MixRateToken[32];
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public int MaxSuccessRate
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public char MixOption
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public char CharmOption
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public char ChaosCharmOption
//		{
//			get;
//			init;
//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public MixRecipeItem[] Sources
//		{
//			get;
//			init;
//		} = new MixRecipeItem[8];
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public int NumSources
//		{
//			get;
//			init;
//		}

	class ChaosMixEvaluation final
	{
	public:
		MixRecipe *getCurrentRecipe() const;

		static IReadOnlyList<MixRecipe*> *GetChaosMachineRecipes();

		static ChaosMixEvaluation *EvaluateChaosMachine(IReadOnlyList<InventoryItem*> *items);

		// ─────────────────────────── Parsing ───────────────────────────

	private:
		static MixDatabaseState *LoadInternal();

		static MixRecipe *ParseRecipe(std::vector<unsigned char> &data);

		// ──────────────────────── Evaluation ─────────────────────────

	private:
		class MixEvalState final
		{
		public:
			bool FindLuck = false;
			unsigned int TotalItemValue = 0;
			unsigned int ExcellentItemValue = 0;
			unsigned int EquipmentItemValue = 0;
			unsigned int WingItemValue = 0;
			unsigned int SetItemValue = 0;
			unsigned int TotalNonJewelItemValue = 0;
			int FirstItemLevel = 0;
		};

	private:
		class MixItem final
		{
		public:
			short Type = 0;
			int Level = 0;
			int Option = 0;
			int Durability = 0;
			int Count = 0;
			int TestCount = 0;
			MixSpecialItem SpecialItem = static_cast<MixSpecialItem>(0);
			bool IsCharmItem = false;
			bool IsChaosCharmItem = false;
			bool IsJewelItem = false;
			bool MixLuck = false;
			bool IsEquipment = false;
			bool IsWing = false;
			unsigned int MixValue = 0;
			InventoryItem *SourceItem;
		};

	private:
		static Lazy<std::unordered_set<short>> *const s_wingTypes;

		static std::vector<MixItem*> BuildMixItems(IReadOnlyList<InventoryItem*> *items);

		static void ResetTestCounts(std::vector<MixItem*> &items);

		static bool IsOptionItem(MixRecipeItem *const item);

		static bool CheckItem(MixRecipeItem *const recipeItem, MixItem *source);

		static bool CheckRecipeSub(MixRecipe *recipe, std::vector<MixItem*> &mixItems, MixEvalState *&state);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
