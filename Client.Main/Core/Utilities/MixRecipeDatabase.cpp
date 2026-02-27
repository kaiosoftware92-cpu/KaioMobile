//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MixRecipeDatabase.h"
#include "../../Controls/UI/Game/Inventory/InventoryItem.h"
#include "../../Constants.h"

using namespace Client::Data;
using namespace Client::Main;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Core::Utilities
{

	MixRecipe *ChaosMixEvaluation::getCurrentRecipe() const
	init;
}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			public MixRecipe MostSimilarRecipe
	//		{
	//			get;
	//			init;
	//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			public int SuccessRate
	//		{
	//			get;
	//			init;
	//		}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			public uint RequiredZen
	//		{
	//			get;
	//			init;
	//		}
		}

	public:
		class MixRecipeDatabase final
		{
		private:
			static constexpr int MaxMixTypes = 14;
			static constexpr int RecipeSizeBytes = 656;


ILogger *const ChaosMixEvaluation::MixRecipeDatabase::s_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger(L"MixRecipeDatabase");
			static ILogger *const s_logger;

		private:
			class MixDatabaseState final
			{
public:
	std::vector<IReadOnlyList<MixRecipe*>*> getRecipesByType() const;

	std::vector<IReadOnlyList<MixRecipe*>*> ChaosMixEvaluation::MixRecipeDatabase::MixDatabaseState::getRecipesByType() const
			init;
			}


Lazy<MixDatabaseState*> *const ChaosMixEvaluation::MixRecipeDatabase::MixDatabaseState::s_state = new Lazy<MixDatabaseState*>(LoadInternal, isThreadSafe: true);
private:
	static Lazy<MixDatabaseState*> *const s_state;

public:
	static IReadOnlyList<MixRecipe*> *GetRecipes(MixInventoryType type);

	IReadOnlyList<MixRecipe*> *ChaosMixEvaluation::MixRecipeDatabase::MixDatabaseState::GetRecipes(MixInventoryType type)
	{
			auto list = s_state->Value->RecipesByType[static_cast<int>(type)];
			return (list != nullptr) ? list : Array::Empty<MixRecipe*>();
	}

	IReadOnlyList<MixRecipe*> *ChaosMixEvaluation::MixRecipeDatabase::MixDatabaseState::GetChaosMachineRecipes()
	{
		// Chaos Goblin uses the first three mix groups.
		return GetRecipes(MixInventoryType::GoblinNormal).Concat(GetRecipes(MixInventoryType::GoblinChaosItem))->Concat(GetRecipes(MixInventoryType::GoblinAdd380))->ToList();
	}

	ChaosMixEvaluation *ChaosMixEvaluation::MixRecipeDatabase::MixDatabaseState::EvaluateChaosMachine(IReadOnlyList<InventoryItem*> *items)
	{
		auto recipes = GetChaosMachineRecipes();
		if (recipes->Count == 0)
		{
			return new ChaosMixEvaluation();
		}

		auto mixItems = BuildMixItems(items);

		// 1) Exact match
		for (auto recipe : *recipes)
		{
			ResetTestCounts(mixItems);
			std::any evalState;
			if (CheckRecipeSub(recipe, mixItems, evalState))
			{
				auto successRate = CalcMixRate(recipe, mixItems, evalState);
				auto requiredZen = CalcRequiredZen(recipe, successRate);
				ChaosMixEvaluation *tempVar = new ChaosMixEvaluation();
				tempVar->CurrentRecipe = recipe;
				tempVar->MostSimilarRecipe = recipe;
				tempVar->SuccessRate = successRate;
				tempVar->RequiredZen = requiredZen;

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was used in a 'return' or 'throw' statement.
				return tempVar;
			}
		}

		// 2) Similar recipe (best effort)
		ResetTestCounts(mixItems);
		auto similar = FindMostSimilarRecipe(recipes, mixItems);
		ChaosMixEvaluation *tempVar2 = new ChaosMixEvaluation();
		tempVar2->CurrentRecipe = nullptr;
		tempVar2->MostSimilarRecipe = similar;
		tempVar2->SuccessRate = 0;
		tempVar2->RequiredZen = 0;

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was used in a 'return' or 'throw' statement.
		return tempVar2;
	}

	MixDatabaseState *ChaosMixEvaluation::MixRecipeDatabase::MixDatabaseState::LoadInternal()
	{
		auto recipesByType = std::vector<IReadOnlyList<MixRecipe*>*>(MaxMixTypes);
		for (int i = 0; i < recipesByType.size(); i++)
		{
			recipesByType[i] = Array::Empty<MixRecipe*>();
		}


		try
		{
			auto mixPath = FileSystem::combine(Constants::DataPath, L"Local", L"mix.bmd");
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var stream = File.OpenRead(mixPath);
			{
				auto stream = File::OpenRead(mixPath);;
        
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var br = new BinaryReader(stream);
				{
					auto br = BinaryReader(stream);;
    
					std::vector<unsigned char> headerEnc = br.ReadBytes(sizeof(int) * MaxMixTypes);
					if (headerEnc.size() != sizeof(int) * MaxMixTypes)
					{
						s_logger == nullptr ? nullptr : s_logger::LogWarning(L"mix.bmd header too short: {Len}", headerEnc.size());
						MixDatabaseState *tempVar = new MixDatabaseState();
						tempVar->RecipesByType = recipesByType;

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was used in a 'return' or 'throw' statement.
						return tempVar;
					}
    
					std::vector<unsigned char> header = BuxCryptor::Convert(headerEnc);
					std::vector<int> counts(MaxMixTypes);
					for (int i = 0; i < counts.size(); i++)
					{
						counts[i] = BitConverter::ToInt32(header, i * 4);
					}
    
					long long expectedSize = (sizeof(int) * MaxMixTypes) + (counts.Sum([&] (std::any c)
					{
						std::max(0, c);
					}) * RecipeSizeBytes);
					if (stream.CanSeek && stream.Length != expectedSize)
					{
						s_logger == nullptr ? nullptr : s_logger::LogWarning(L"mix.bmd size mismatch. Expected {Expected} bytes, actual {Actual} bytes.", expectedSize, stream.Length);
					}
    
					for (int mixType = 0; mixType < MaxMixTypes; mixType++)
					{
						int count = counts[mixType];
						if (count <= 0)
						{
							recipesByType[mixType] = Array::Empty<MixRecipe*>();
							continue;
						}
    
						auto list = std::vector<MixRecipe*>(count);
						for (int i = 0; i < count; i++)
						{
							std::vector<unsigned char> recEnc = br.ReadBytes(RecipeSizeBytes);
							if (recEnc.size() != RecipeSizeBytes)
							{
								s_logger == nullptr ? nullptr : s_logger::LogWarning(L"mix.bmd truncated while reading recipe. mixType={MixType}, idx={Idx}, got={Len}.", mixType, i, recEnc.size());
								break;
							}
    
							std::vector<unsigned char> rec = BuxCryptor::Convert(recEnc);
							list.push_back(ParseRecipe(rec));
						}
    
						recipesByType[mixType] = list;
					}
				}
			}
		}
		catch (const std::runtime_error &ex)
		{
			s_logger == nullptr ? nullptr : s_logger::LogError(ex, L"Error while loading mix.bmd.");
			MixDatabaseState *tempVar2 = new MixDatabaseState();
			tempVar2->RecipesByType = recipesByType;

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was used in a 'return' or 'throw' statement.
			return tempVar2;
		}

		s_logger == nullptr ? nullptr : (s_logger::LogInformation(L"Loaded mix.bmd recipes: {Counts}", std::wstring::Join(L",", recipesByType.Select([&] (std::any l)
		{
			return l == nullptr ? nullptr : (l->Count != nullptr) ? l->Count : 0;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
