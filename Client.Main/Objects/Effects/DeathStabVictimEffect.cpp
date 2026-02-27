#include "DeathStabVictimEffect.h"
#include "../WalkerObject.h"
#include "../../MuGame.h"
#include "JointThunderEffect.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public DeathStabVictimEffect(WalkerObject victim)
	DeathStabVictimEffect::DeathStabVictimEffect(WalkerObject *victim) : _victim((victim != nullptr) ? victim : throw std::invalid_argument("victim"))
	{
		_lifeFrames = VictimEffectLifeFrames;

		setIsTransparent(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar(new Vector3(-100.0f, -100.0f, -100.0f), new Vector3(100.0f, 100.0f, 200.0f));
		setBoundingBoxLocal(&tempVar);
	}

	void DeathStabVictimEffect::Update(GameTime *gameTime)
	{
		EffectObject::Update(gameTime);

		if (getStatus() == GameControlStatus::NonInitialized)
		{
			_ = Load();
		}

		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		if (_victim->getStatus() == GameControlStatus::Disposed || _victim->getWorld() == nullptr)
		{
			RemoveSelf();
			return;
		}

		setPosition(_victim->getPosition());

		if (FPSCounter::getInstance()->RandFPSCheck(2))
		{
			SpawnLightningBetweenBones();
		}

		float factor = FPSCounter::getInstance()->getFpsAnimationFactor();
		_lifeFrames -= factor;

		if (_lifeFrames <= 0.0f)
		{
			RemoveSelf();
		}
	}

	void DeathStabVictimEffect::SpawnLightningBetweenBones()
	{
		if (getWorld() == nullptr || _victim->getModel() == nullptr ? nullptr : _victim->getModel()->getBones().empty())
		{
			return;
		}

		auto boneTransforms = _victim->GetBoneTransforms();
		if (boneTransforms.empty() || boneTransforms.size() < 2)
		{
			return;
		}

		int boneCount = boneTransforms.size();
		int bone1Index = MuGame::getRandom()->Next(0, boneCount);
		int bone2Index = MuGame::getRandom()->Next(0, boneCount);

		if (bone1Index == bone2Index && boneCount > 1)
		{
			bone2Index = (bone2Index + 1) % boneCount;
		}

		Vector3 *bone1Pos = boneTransforms[bone1Index]->Translation;
		Vector3 *bone2Pos = boneTransforms[bone2Index]->Translation;

		Vector3 *midPoint = (bone1Pos + bone2Pos) * 0.5f;
		float distance = Vector3::Distance(bone1Pos, bone2Pos);

		Vector3 *direction = bone2Pos - bone1Pos;
		if (direction->LengthSquared() > 0.001f)
		{
			direction->Normalize();
		}
		else
		{
			direction = Vector3::UnitZ;
		}

		float angleZ = MathF::Atan2(direction->Y, direction->X);

		auto lightning = new JointThunderEffect();
		lightning->setPosition(midPoint);
		Vector3 tempVar(0.0f, 0.0f, angleZ);
		lightning->setAngle(&tempVar);
		lightning->setScale(MathF::Max(distance / 50.0f, 0.5f));
		lightning->setLight(Vector3::One);

		if (_victim->getParent() != nullptr)
		{
			_victim->getParent()->getChildren()->Add(lightning);
		}
		else
		{
			getWorld()->getObjects()->Add(lightning);
		}

		_ = lightning->Load();

		DestroyOldLightningBolts();

//C# TO C++ CONVERTER TODO TASK: A 'delete lightning' statement was not added since lightning was passed to a method or constructor. Handle memory management manually.
	}

	void DeathStabVictimEffect::DestroyOldLightningBolts()
	{
		if (getWorld() == nullptr)
		{
			return;
		}

		int lightningCount = 0;
		for (int i = getWorld()->getObjects()->getCount() - 1; i >= 0; i--)
		{
			if (dynamic_cast<JointThunderEffect*>(getWorld()->getObjects()[i]) != nullptr)
			{
				lightningCount++;
				if (lightningCount > MaxActiveLightningBolts)
				{
					getWorld()->getObjects()[i]->Dispose();
					getWorld()->getObjects()->RemoveAt(i);
				}
			}
		}
	}

	void DeathStabVictimEffect::RemoveSelf()
	{
		if (getParent() != nullptr)
		{
			getParent()->getChildren()->Remove(this);
		}
		else
		{
			getWorld() == nullptr ? nullptr : getWorld()->RemoveObject(this);
		}

		delete this;
	}
}
