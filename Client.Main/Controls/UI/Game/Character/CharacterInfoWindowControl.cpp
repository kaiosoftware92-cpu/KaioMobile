//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "CharacterInfoWindowControl.h"
#include "../../../../MuGame.h"
#include "../../../../Constants.h"
#include "../../MessageWindow.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Networking;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets;
using namespace Client::Main::Helpers;

namespace Client::Main::Controls::UI::Game::Character
{

const std::vector<float> CharacterInfoWindowControl::s_statRowY = {140.0f, 200.0f, 270.0f, 340.0f, 410.0f};
const std::vector<std::wstring> CharacterInfoWindowControl::s_statShortNames = {L"STR", L"AGI", L"STA", L"ENE", L"CMD"};
const std::vector<std::wstring> CharacterInfoWindowControl::s_tableTexturePaths = {L"Interface/newui_item_table01(L).tga", L"Interface/newui_item_table01(R).tga", L"Interface/newui_item_table02(L).tga", L"Interface/newui_item_table02(R).tga", L"Interface/newui_item_table03(Up).tga", L"Interface/newui_item_table03(Dw).tga", L"Interface/newui_item_table03(L).tga", L"Interface/newui_item_table03(R).tga"};
const std::vector<std::wstring> CharacterInfoWindowControl::s_additionalPreloadTextures = {L"Interface/newui_msgbox_back.jpg", L"Interface/newui_item_back04.tga", L"Interface/newui_item_back02-L.tga", L"Interface/newui_item_back02-R.tga", L"Interface/newui_item_back03.tga", L"Interface/newui_cha_textbox02.tga", L"Interface/newui_chainfo_btn_level.tga", L"Interface/newui_exit_00.tga", L"Interface/newui_chainfo_btn_quest.tga", L"Interface/newui_chainfo_btn_pet.tga", L"Interface/newui_chainfo_btn_master.tga"};

	CharacterInfoWindowControl::CharacterInfoTextEntry::CharacterInfoTextEntry(Vector2 *basePosition, float fontScale, Color *color, TextAlignment alignment)
	{
		setBasePosition(basePosition);
		setFontScale(fontScale);
		setColor(color);
		setAlignment(alignment);
	}

	Vector2 *CharacterInfoWindowControl::CharacterInfoTextEntry::getBasePosition() const
	{
		return BasePosition;
	}

	void CharacterInfoWindowControl::CharacterInfoTextEntry::setBasePosition(Vector2 *value)
	{
		BasePosition = value;
	}

	std::wstring CharacterInfoWindowControl::CharacterInfoTextEntry::getText() const
	{
		return Text;
	}

	void CharacterInfoWindowControl::CharacterInfoTextEntry::setText(const std::wstring &value)
	{
		Text = value;
	}

	Color *CharacterInfoWindowControl::CharacterInfoTextEntry::getColor() const
	{
		return Color;
	}

	void CharacterInfoWindowControl::CharacterInfoTextEntry::setColor(Color *value)
	{
		Color = value;
	}

	float CharacterInfoWindowControl::CharacterInfoTextEntry::getFontScale() const
	{
		return FontScale;
	}

	void CharacterInfoWindowControl::CharacterInfoTextEntry::setFontScale(float value)
	{
		FontScale = value;
	}

	TextAlignment CharacterInfoWindowControl::CharacterInfoTextEntry::getAlignment() const
	{
		return Alignment;
	}

	void CharacterInfoWindowControl::CharacterInfoTextEntry::setAlignment(TextAlignment value)
	{
		Alignment = value;
	}

	bool CharacterInfoWindowControl::CharacterInfoTextEntry::getVisible() const
	{
		return Visible;
	}

	void CharacterInfoWindowControl::CharacterInfoTextEntry::setVisible(bool value)
	{
		Visible = value;
	}

	CharacterInfoWindowControl::CharacterInfoButton::CharacterInfoButton(Rectangle *baseBounds, Texture2D *texture, std::optional<Rectangle*> &normalRect, std::optional<Rectangle*> &hoverRect, std::optional<Rectangle*> &pressedRect, std::function<void()> onClick)
	{
		setBaseBounds(baseBounds);
		Texture = texture;
		NormalRect = normalRect;
		HoverRect = hoverRect;
		PressedRect = pressedRect;
		FrameSize = !normalRect ? nullptr : (normalRect.Size != nullptr) ? normalRect.Size : baseBounds->Size;
		OnClick = onClick;
	}

	Rectangle *CharacterInfoWindowControl::CharacterInfoButton::getBaseBounds() const
	{
		return BaseBounds;
	}

	void CharacterInfoWindowControl::CharacterInfoButton::setBaseBounds(Rectangle *value)
	{
		BaseBounds = value;
	}

	Texture2D *CharacterInfoWindowControl::CharacterInfoButton::getTexture() const
	{
		return Texture;
	}

	std::optional<Rectangle*> CharacterInfoWindowControl::CharacterInfoButton::getNormalRect() const
	{
		return NormalRect;
	}

	std::optional<Rectangle*> CharacterInfoWindowControl::CharacterInfoButton::getHoverRect() const
	{
		return HoverRect;
	}

	std::optional<Rectangle*> CharacterInfoWindowControl::CharacterInfoButton::getPressedRect() const
	{
		return PressedRect;
	}

	Point *CharacterInfoWindowControl::CharacterInfoButton::getFrameSize() const
	{
		return FrameSize;
	}

	std::function<void()> CharacterInfoWindowControl::CharacterInfoButton::getOnClick() const
	{
		return OnClick;
	}

	bool CharacterInfoWindowControl::CharacterInfoButton::getVisible() const
	{
		return Visible;
	}

	void CharacterInfoWindowControl::CharacterInfoButton::setVisible(bool value)
	{
		Visible = value;
	}

	bool CharacterInfoWindowControl::CharacterInfoButton::getEnabled() const
	{
		return Enabled;
	}

	void CharacterInfoWindowControl::CharacterInfoButton::setEnabled(bool value)
	{
		Enabled = value;
	}

	CharacterInfoWindowControl::CharacterInfoWindowControl() : _logger(MuGame::getAppLoggerFactory()->CreateLogger<CharacterInfoWindowControl*>())
	{
		Point tempVar(WINDOW_WIDTH, WINDOW_HEIGHT);
		setControlSize(&tempVar);
		setViewSize(getControlSize());
		setAutoViewSize(false);
		setInteractive(true);
		setVisible(false);

		_networkManager = MuGame::getNetwork();
		if (_networkManager == nullptr)
		{
			_logger->LogWarning(L"NetworkManager is null in CharacterInfoWindowControl constructor. Stat increase functionality may not work.");
		}
		else
		{
			// Subscribe to attack speed changes to refresh UI
			auto characterState = _networkManager->GetCharacterState();
			if (characterState != nullptr)
			{
				characterState->AttackSpeedsChanged->addListener(L"OnAttackSpeedsChanged", [&] () {OnAttackSpeedsChanged();});
			}
		}
	}

	std::vector<std::wstring> CharacterInfoWindowControl::GetPreloadTexturePaths()
	{
		return s_additionalPreloadTextures.Concat(s_tableTexturePaths);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *CharacterInfoWindowControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();

		auto tl = TextureLoader::getInstance();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_backgroundTexture = await tl->PrepareAndGetTexture(L"Interface/newui_msgbox_back.jpg");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_topFrameTexture = await tl->PrepareAndGetTexture(L"Interface/newui_item_back04.tga");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_leftFrameTexture = await tl->PrepareAndGetTexture(L"Interface/newui_item_back02-L.tga");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
