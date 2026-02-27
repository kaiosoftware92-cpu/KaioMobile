//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "RagefulBlowEffect.h"
#include "../WalkerObject.h"
#include "../../MuGame.h"
#include "../../Constants.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

const std::wstring RagefulBlowEffect::WaveModelPath = L"Skill/flashing.bmd";
const std::wstring RagefulBlowEffect::TailModelPath = L"Skill/tail.bmd";
const std::wstring RagefulBlowEffect::EarthQuakeBasePath = L"Skill/EarthQuake.bmd";
const std::wstring RagefulBlowEffect::ExplosionTexturePath = L"Effect/Explotion01.jpg";
const std::wstring RagefulBlowEffect::JointSparkTexturePath = L"Effect/Spark01.jpg";
const std::wstring RagefulBlowEffect::SparkTexturePath = L"Effect/Spark02.jpg";
const std::wstring RagefulBlowEffect::SoundStrike1 = L"Sound/eRageBlow_1.wav";
const std::wstring RagefulBlowEffect::SoundStrike2 = L"Sound/eRageBlow_2.wav";
const std::wstring RagefulBlowEffect::SoundStrike3 = L"Sound/eRageBlow_3.wav";

	RagefulBlowEffect::RagefulSubEffect::RagefulSubEffect(const std::wstring &path, float lifetimeFrames, bool additive, int blendMesh)
	{
		ModelPath = path;
		LifeTimeFrames = lifetimeFrames;
		setContinuousAnimation(true);
		setAnimationSpeed(4.0f);
		setLightEnabled(true);
		setIsTransparent(true);
		setDepthState(DepthStencilState::DepthRead);
		setBlendState(additive ? getBlendState()->Additive : getBlendState()->NonPremultiplied);
		setBlendMeshState(additive ? getBlendState()->Additive : getBlendState()->NonPremultiplied);
		setBlendMesh(blendMesh);
		setBlendMeshLight(1.0f);
	}

	std::wstring RagefulBlowEffect::RagefulSubEffect::getModelPath() const
	{
		return ModelPath;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *RagefulBlowEffect::RagefulSubEffect::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(getModelPath()));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void RagefulBlowEffect::RagefulSubEffect::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		float factor = FPSCounter::getInstance()->getFpsAnimationFactor();
		UpdateEffect(factor);

		LifeTimeFrames -= factor;
		if (LifeTimeFrames <= 0.0f)
		{
			RemoveSelf();
		}
	}

	void RagefulBlowEffect::RagefulSubEffect::RemoveSelf()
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

	RagefulBlowEffect::RagefulWaveEffect::RagefulWaveEffect(const std::wstring &path, float lifetimeFrames) : RagefulSubEffect(path, lifetimeFrames, additive: true, blendMesh: 0)
	{
		setScale(0.5f);
		setBlendMeshLight(1.5f);
	}

	void RagefulBlowEffect::RagefulWaveEffect::UpdateEffect(float factor)
	{
		if (getScale() > 2.0f)
		{
			setScale(getScale() + 0.1f * factor);
			Vector3 tempVar(getPosition()->X - (1.0f * factor), getPosition()->Y, getPosition()->Z - (1.5f * factor));
			setPosition(&tempVar);
			setBlendMeshLight(LifeTimeFrames / 30.0f);
		}
		else
		{
			setScale(getScale() + 1.2f * factor);
			Vector3 tempVar2(getPosition()->X - (1.2f * factor), getPosition()->Y, getPosition()->Z - (1.8f * factor));
			setPosition(&tempVar2);
		}
	}

	RagefulBlowEffect::RagefulTailEffect::RagefulTailEffect(const std::wstring &path, float lifetimeFrames) : RagefulSubEffect(path, lifetimeFrames, additive: true, blendMesh: -2)
	{
		setScale(1.0f);
		Vector3 tempVar(0.0f, 0.0f, MathHelper::ToRadians(45.0f));
		setAngle(&tempVar);
	}

	void RagefulBlowEffect::RagefulTailEffect::UpdateEffect(float factor)
	{
		Vector3 tempVar(getPosition()->X, getPosition()->Y, getPosition()->Z - (_gravity * factor));
		setPosition(&tempVar);
		_gravity += 60.0f * factor;
		setBlendMeshLight(LifeTimeFrames / 20.0f);
	}

	RagefulBlowEffect::RagefulEarthQuakeEffect::RagefulEarthQuakeEffect(const std::wstring &path, int variant, float lifetimeFrames) : RagefulSubEffect(path, lifetimeFrames, additive: true, blendMesh: -2), _variant(variant)
	{
	}

	void RagefulBlowEffect::RagefulEarthQuakeEffect::UpdateEffect(float factor)
	{
		switch (_variant)
		{
			case 1:
			case 4:
			case 7:
				setBlendMeshLight((LifeTimeFrames * 0.1f) / 3.0f);
				if (LifeTimeFrames < 10.0f)
				{
					Vector3 tempVar(getPosition()->X, getPosition()->Y, getPosition()->Z - (0.5f * factor));
					setPosition(&tempVar);
				}
				break;
			case 3:
			case 6:
				setBlendMeshLight((LifeTimeFrames * 0.1f) / 10.0f);
				if (LifeTimeFrames < 13.0f)
				{
					Vector3 tempVar2(getPosition()->X, getPosition()->Y, getPosition()->Z - (0.5f * factor));
					setPosition(&tempVar2);
				}
				break;
			case 2:
				if (LifeTimeFrames >= 10.0f)
				{
					setBlendMeshLight(((20.0f - LifeTimeFrames) * 0.1f));
				}
				else
				{
					if (LifeTimeFrames < 5.0f)
					{
						Vector3 tempVar3(getPosition()->X, getPosition()->Y, getPosition()->Z - (0.5f * factor));
						setPosition(&tempVar3);
					}
					setBlendMeshLight(LifeTimeFrames * 0.1f);
				}

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
