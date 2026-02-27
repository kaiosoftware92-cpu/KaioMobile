#pragma once

#include "../MonsterObject.h"
#include "../Client.Main.Objects.ModelObject.h"
#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class MonsterObject; }

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [NpcInfo(2, "Budge Dragon")] public class BudgeDragon : MonsterObject
	class BudgeDragon : public MonsterObject
	{
	private:
		ILogger *_logger = ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ModelObject::getAppLoggerFactory()->CreateLogger<MonsterObject*>();

	public:
		virtual ~BudgeDragon()
		{
			delete _logger;
		}

		BudgeDragon();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	protected:
		void OnIdle() override;

		void OnStartWalk() override;

	public:
		void OnPerformAttack(int attackType = 1) override;

		void OnReceiveDamage() override;

		void OnDeathAnimationStart() override;
	};
}
