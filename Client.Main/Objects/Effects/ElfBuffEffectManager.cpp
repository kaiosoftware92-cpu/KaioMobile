//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ElfBuffEffectManager.h"
#include "ElfBuffMistEmitter.h"
#include "../../MuGame.h"
#include "ElfBuffOrbitingLight.h"
#include "../WorldObject.h"

using namespace Client::Main;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Scenes;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects
{

ElfBuffEffectManager *ElfBuffEffectManager::Instance;

	ElfBuffEffectManager *ElfBuffEffectManager::getInstance()
	{
		return Instance;
	}

	void ElfBuffEffectManager::setInstance(ElfBuffEffectManager *value)
	{
		Instance = value;
	}

	ElfBuffMistEmitter *ElfBuffEffectManager::BuffVisualSet::getLeft() const
	init;
}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public ElfBuffMistEmitter Right
	//			{
	//				get;
	//				init;
	//			}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//				public List<ElfBuffOrbitingLight> Orbits
	//			{
	//				get;
	//				init;
	//			} = new();
			}

		private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<ushort, BuffVisualSet> _visuals = new();
			std::unordered_map<unsigned short, BuffVisualSet*> _visuals = std::unordered_map<unsigned short, BuffVisualSet*>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly HashSet<ushort> _activePlayers = new();
			std::unordered_set<unsigned short> _activePlayers = std::unordered_set<unsigned short>();

		public:
			private *ElfBuffEffectManager();

	private *ElfBuffEffectManager::BuffVisualSet::ElfBuffEffectManager()
	{
	setInstance(this);
	}

	void ElfBuffEffectManager::BuffVisualSet::HandleBuff(unsigned char effectId, unsigned short playerId, bool isActive)
	{
		if (effectId != 3)
		{
			return;
		}

		unsigned short maskedId = static_cast<unsigned short>(playerId & 0x7FFF);

		MuGame::ScheduleOnMainThread([&] ()
		{
			if (isActive)
			{
				_activePlayers.Add(maskedId);
				Attach(maskedId);
			}
			else
			{
				_activePlayers.Remove(maskedId);
				Detach(maskedId);
			}
		});
	}

	void ElfBuffEffectManager::BuffVisualSet::Attach(unsigned short playerId)
	{
		if (!_activePlayers.Contains(playerId))
		{
			return;
		}

		TValue existing;
		if (_visuals.TryGetValue(playerId, existing))
		{
			if (IsAlive(existing->Left) && IsAlive(existing::Right) && AreAlive(existing::Orbits))
			{
				return;
			}

			Detach(playerId);
		}

		not_Keyword *GameScene = dynamic_cast<not_Keyword*>(MuGame::getInstance()->getActiveScene());
		if (MuGame::getInstance() == nullptr ? nullptr : GameScene != nullptr gameScene)
		{
			return;
		}

		not_Keyword *WalkableWorldControl = dynamic_cast<not_Keyword*>(gameScene::World);
		if (WalkableWorldControl != nullptr world || world::Status != GameControlStatus::Ready)
		{
			return;
		}

		PlayerObject *target = world::FindPlayerById(playerId);
		if (target == nullptr && gameScene::Hero != nullptr && gameScene::Hero->NetworkId == playerId)
		{
			target = gameScene::Hero;
		}

		if (target == nullptr || target->getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		Vector3 tempVar(-6.0f, 0.0f, 16.0f);
		auto left = CreateEmitter(target, PlayerObject::LeftHandBoneIndex, &tempVar);
		Vector3 tempVar2(6.0f, 0.0f, 16.0f);
		auto right = CreateEmitter(target, PlayerObject::RightHandBoneIndex, &tempVar2);
		std::vector<ElfBuffOrbitingLight*> orbits = CreateOrbits(target);

		world::Objects->Add(left);
		world::Objects->Add(right);
		for (int i = 0; i < orbits.size(); i++)
		{
			world::Objects->Add(orbits[i]);
		}

		_ = left->Load();
		_ = right->Load();
		for (int i = 0; i < orbits.size(); i++)
		{
			_ = orbits[i]->Load();
		}

		BuffVisualSet *tempVar3 = new BuffVisualSet();
		tempVar3->Left = left;
		tempVar3->Right = right;
		tempVar3->Orbits = orbits;
		_visuals[playerId] = tempVar3;

		delete tempVar3;
	}

	void ElfBuffEffectManager::BuffVisualSet::EnsureBuffsForPlayer(unsigned short playerId)
	{
		if (_activePlayers.Contains(playerId))
		{
			Attach(playerId);
		}
	}

	void ElfBuffEffectManager::BuffVisualSet::Detach(unsigned short playerId)
	{
		TValue visuals;
		if (!_visuals.TryGetValue(playerId, visuals))
		{
			return;
		}

		_visuals.Remove(playerId);

		RemoveObject(visuals->Left);
		RemoveObject(visuals::Right);
		if (visuals::Orbits != nullptr)
		{
			for (int i = 0; i < visuals::Orbits->Count; i++)
			{
				RemoveObject(visuals::Orbits[i]);
			}
		}
	}

	ElfBuffMistEmitter *ElfBuffEffectManager::BuffVisualSet::CreateEmitter(PlayerObject *target, int boneIndex, Vector3 *offset)
	{
		return new ElfBuffMistEmitter(target, boneIndex, offset);
	}

	std::vector<ElfBuffOrbitingLight*> ElfBuffEffectManager::BuffVisualSet::CreateOrbits(PlayerObject *target)
	{
		float tempVar = target.getTotalScale();
		float scale = MathHelper::Clamp(target == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : 1.0f, 0.6f, 1.4f);

		// Create two layers of orbiting lights for richer visual effect
		// Orbits encompass the entire player model
		// Inner layer: 3 orbs at mid height
		// Outer layer: 3 orbs at varied heights
		constexpr int innerCount = 3;
		constexpr int outerCount = 3;
		int totalCount = innerCount + outerCount;

		// Tuned a bit tighter so orbs sit closer to the player model
		float innerRadius = 65.0f * scale;
		float outerRadius = 95.0f * scale;
		float innerHeight = 70.0f * scale;
		float outerHeight = 95.0f * scale;

		auto list = std::vector<ElfBuffOrbitingLight*>(totalCount);

		// Inner layer orbs - mid-body height
		for (int i = 0; i < innerCount; i++)
		{
			float radiusJitter = MathHelper::Lerp(-8.0f, 12.0f, static_cast<float>(MuGame::getRandom()->NextDouble()));

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
