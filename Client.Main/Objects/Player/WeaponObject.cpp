//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "WeaponObject.h"
#include "../../Constants.h"
#include "../../Models/GameControlStatus.h"
#include "../../../Client.Data/BMD/BMDTextureVertex.h"

using namespace Client::Data;
using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Client::Data::BMD;

namespace Client::Main::Objects::Player
{

	int WeaponObject::getType() const
	{
		return _type;
	}

	void WeaponObject::setType(int value)
	{
		if (_type != value)
		{
			_type = value;
			_ = OnChangeTypeAsync();
		}
	}

	bool WeaponObject::getIsRightHand() const
	{
		return IsRightHand;
	}

	void WeaponObject::setIsRightHand(bool value)
	{
		IsRightHand = value;
	}

	std::wstring WeaponObject::getTexturePath() const
	{
		return TexturePath;
	}

	void WeaponObject::setTexturePath(const std::wstring &value)
	{
		TexturePath = value;
	}

	unsigned char WeaponObject::getItemGroup() const
	{
		return ItemGroup;
	}

	void WeaponObject::setItemGroup(unsigned char value)
	{
		ItemGroup = value;
	}

	WeaponObject::WeaponObject()
	{
		setRenderShadow(true);
		setLinkParentAnimation(true);

		if (Constants::ENABLE_WEAPON_TRAIL)
		{
			_trail = new WeaponTrailEffect();
			_trail->setHidden(true);
			_trail->setSamplePoint([&] () {return SampleWeaponTip();});
			getChildren()->Add(_trail);
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangeTypeAsync()
	Task *WeaponObject::OnChangeTypeAsync()
	{
		setParentBoneLink(getIsRightHand() ? 10 : 15);

		std::wstring modelPath = GetWeaponPath(getType());
		if (modelPath.empty())
		{
			setModel(nullptr);
			return;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(modelPath));
		if (getModel() == nullptr)
		{
			_logger == nullptr ? nullptr : _logger->LogWarning(L"WeaponObject: Failed to load model for Type {Type}. Path: {Path}", getType(), modelPath);
			setStatus(Models::GameControlStatus::Error);
		}
		else
		{
			UpdateTrailFromModel();
		}
	}

	std::wstring WeaponObject::GetWeaponPath(int type)
	{
		auto modelType = static_cast<ModelType>(type);
		int groupBase = type / 512 * 512;
		int id = type - groupBase;

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
		std::wstring category = StringHelper::split((static_cast<ModelType>(groupBase)).ToString()->Replace(L"ITEM_GROUP_", L""), L'_')[0];

		if (category == L"MACE")
		{
			category = L"Mace";
		}

		if (id >= 0)
		{
			return std::wstring::Format(L"Item/{0}{1:D2}.bmd", category, id + 1);
		}

		return L"";
	}

	void WeaponObject::Update(GameTime *gameTime)
	{
		if (_trail != nullptr && (_trailLevelCache != getItemLevel() || _trailExcellentCache != getIsExcellentItem() || _trailAncientCache != getIsAncientItem()))
		{
			RefreshTrailColor();
		}

		ModelObject::Update(gameTime);
		// Force invalidation is now handled at parent level in ModelObject.Update()
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *WeaponObject::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::LoadContent();
		UpdateTrailFromModel();
	}

	void WeaponObject::UpdateTrailFromModel()
	{
		if (_trail == nullptr)
		{
			return;
		}

		_trail->SetTipFromModel(getModel());
		ComputeTrailTip(getModel());
		RefreshTrailColor();
	}

	void WeaponObject::RefreshTrailColor()
	{
		if (_trail == nullptr)
		{
			return;
		}

		_trail->SetTrailColor(GetTrailColor());

		_trailLevelCache = getItemLevel();
		_trailExcellentCache = getIsExcellentItem();
		_trailAncientCache = getIsAncientItem();
	}

	Color *WeaponObject::GetTrailColor()
	{
		if (getIsAncientItem())
		{
			return new Color(0.45f, 0.9f, 1.0f);
		}
		if (getIsExcellentItem())
		{
			return new Color(0.5f, 1.0f, 0.6f);
		}
		if (getItemLevel() >= 7)
		{
			return new Color(1.0f, 0.82f, 0.55f);
		}
		return new Color(0.8f, 0.9f, 1.0f);
	}

	Vector3 *WeaponObject::SampleWeaponTip()
	{
		if (_trailTipBone >= 0 && !getBoneTransform().empty() && _trailTipBone < getBoneTransform().size())
		{
			Vector3 *animated = Vector3::Transform(_trailTipLocal, getBoneTransform()[_trailTipBone]);
			return Vector3::Transform(animated, getWorldPosition());
		}

		// Fallback: use object origin (no tip data).
		return Vector3::Transform(_trailTipLocal, getWorldPosition());
	}

	void WeaponObject::ComputeTrailTip(BMD *model)
	{
		_trailTipBone = -1;
		_trailTipLocal = Vector3::Zero;

		if (model == nullptr ? nullptr : model->getMeshes().empty() || model->getMeshes().empty())
		{
			return;
		}

		std::vector<Matrix*> restBones = BuildRestPose(model);
		if (restBones.empty())
		{
			return;
		}

		Vector3 *min = new Vector3(std::numeric_limits<float>::max());
		Vector3 *max = new Vector3(std::numeric_limits<float>::lowest());
		Vector3 *sum = Vector3::Zero;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
