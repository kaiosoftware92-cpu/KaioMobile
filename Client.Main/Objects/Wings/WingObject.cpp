//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "WingObject.h"
#include "../SpriteObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Effects;
using namespace Client::Data::BMD;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controls::UI::Game::Inventory;

namespace Client::Main::Objects::Wings
{

	int CustomEffect::getBoneID() const
	{
		return BoneID;
	}

	void CustomEffect::setBoneID(int value)
	{
		BoneID = value;
	}

	EffectType CustomEffect::getEffectID() const
	{
		return EffectID;
	}

	void CustomEffect::setEffectID(EffectType value)
	{
		EffectID = value;
	}

	Vector3 *CustomEffect::getAngle() const
	{
		return Angle;
	}

	void CustomEffect::setAngle(Vector3 *value)
	{
		Angle = value;
	}

	Vector3 *CustomEffect::getPosition() const
	{
		return Position;
	}

	void CustomEffect::setPosition(Vector3 *value)
	{
		Position = value;
	}

	float CustomEffect::getScale() const
	{
		return Scale;
	}

	void CustomEffect::setScale(float value)
	{
		Scale = value;
	}

	Vector3 *CustomEffect::getColor() const
	{
		return Color;
	}

	void CustomEffect::setColor(Vector3 *value)
	{
		Color = value;
	}

	SpriteObject *CustomEffect::getEffect() const
	{
		return Effect;
	}

	void CustomEffect::setEffect(SpriteObject *value)
	{
		Effect = value;
	}

	std::vector<CustomEffect*> WingObject::getEffects() const
	{
		return _effects;
	}

	void WingObject::setEffects(const std::vector<CustomEffect*> &value)
	{
		_effects = value;
	}

Vector3 *const WingObject::CapePositionOffset = new Vector3(-5.0f, 20.0f, -50.0f);
Vector3 *const WingObject::CapeAngleOffset = new Vector3(MathHelper::ToRadians(30.0f), 0.0f, MathHelper::ToRadians(10.0f));

	short WingObject::getType() const
	{
		return _type;
	}

	void WingObject::setType(short value)
	{
		if (_type != value)
		{
			_type = value;
			_ = OnChangeType();
		}
	}

	short WingObject::getItemIndex() const
	{
		return itemIndex;
	}

	void WingObject::setItemIndex(short value)
	{
		if (itemIndex == value)
		{
			return;
		}

		itemIndex = value;
		_ = OnChangeIndex();
	}

	WingObject::WingObject() : _flutterSeed1(((hash >> 0) & 0xFF) / 255.0f * TwoPi), _flutterSeed2(((hash >> 8) & 0xFF) / 255.0f * TwoPi), _flutterSeed3(((hash >> 16) & 0xFF) / 255.0f * TwoPi)
	{
		setRenderShadow(true);
		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->AlphaBlend);
		setBlendMesh(-1);
		setBlendMeshState(getBlendState()->Additive);
		setAlpha(1.0f);
		setLinkParentAnimation(false);
		setParentBoneLink(DefaultWingBoneLink);

		int hash = GetHashCode();
	}

	float WingObject::GetDepthBias()
	{
		// Wings/capes sit very close to the player body. Without a small bias they can be fully
		// occluded by the body depth, especially for capes (e.g., Dark Lord robe).
		return -0.000012f;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangeType()
	Task *WingObject::OnChangeType()
	{
		if (getType() <= 0)
		{
			// Only clear the model if we don't have a valid ItemIndex
			// (ItemIndex is the preferred source when set)
			if (getItemIndex() < 0)
			{
				setModel(nullptr);
			}

			return;
		}

		std::wstring modelPath = FileSystem::combine(L"Item", std::wstring::Format(L"Wing{0:D2}.bmd", getType()));

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(modelPath));

		if (getModel() == nullptr)
		{
			modelPath = FileSystem::combine(L"Item", StringHelper::formatSimple(L"Wing{0}.bmd", getType()));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			setModel(await BMDLoader::getInstance()->Prepare(modelPath));
		}

		setStatus(getModel() == nullptr ? GameControlStatus::Error : GameControlStatus::Ready);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangeIndex()
	Task *WingObject::OnChangeIndex()
	{
		if (getItemIndex() < 0)
		{
			// Only clear the model if we don't have a valid Type
			// (Type is the fallback source when ItemIndex is not set)
			if (getType() <= 0)
			{
				setModel(nullptr);
			}

			return;
		}

		ItemDefinition *itemDefinition = ItemDatabase::GetItemDefinition(12, itemIndex);
		std::wstring modelPath = itemDefinition == nullptr ? L"" : itemDefinition->getTexturePath();
		bool isCape = getItemIndex() == 30;

		if (StringHelper::isEmptyOrWhiteSpace(modelPath))
		{
			// Only Cape of Lord needs a hardcoded fallback model.
			if (getItemIndex() == 30)
			{
				Task<BMD*> tempVar = BMDLoader.getInstance().Prepare(L"Item/DarkLordRobe.bmd");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				setModel(await (tempVar != nullptr) ? tempVar : await BMDLoader::getInstance()->Prepare(L"Item/DarkLordRobe02.bmd"));
			}
			else
			{
				setModel(nullptr);
			}
		}
		else
		{
			std::wstring normalized = StringHelper::replace(modelPath, L"\\", L"/");

			if (normalized.find(L"DarkLordRobe", StringComparison::OrdinalIgnoreCase) != std::wstring::npos)
			{
				isCape = true;
			}

			if (normalized.find(L"Item/Wing/", StringComparison::OrdinalIgnoreCase) != std::wstring::npos)
			{
				normalized = FileSystem::combine(L"Item", FileSystem::getFileName(normalized))->Replace(L"\\", L"/");
			}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
