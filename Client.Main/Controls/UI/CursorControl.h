#pragma once

#include <string>
#include <vector>
#include <any>
#include <typeinfo>

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Graphics;
using namespace Client::Main::Objects::NPCS;
using namespace Client::Main::Objects::Monsters;
using namespace Client::Main::Objects::Player;
using namespace Client::Main;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Xna::Framework::Input::Touch;
using namespace Client::Main::Objects;

class CursorControl : public SpriteControl
{
public:
	std::vector<Vector2*> DefaultAnimation = {new Vector2(0, 0)};
	std::vector<Vector2*> TalkAnimation =
	{
		new Vector2(0, 0),
		new Vector2(1, 0),
		new Vector2(0, 1),
		new Vector2(1, 1)
	};
	std::vector<Vector2*> CurrentAnimation;
private:
	int animationIndex = 0;
	double animationTimer = 0;
	double animationSpeed = 0.1;
	std::vector<std::type_info> restPlaceTypes;
	std::wstring currentTexturePath = L"";
	std::vector<Vector2*> currentAnimationState;

	// BringToFront throttling - no need to call every frame
	double _bringToFrontTimer = 0;
	static constexpr double BRING_TO_FRONT_INTERVAL = 0.5; // seconds

public:
	CursorControl();

	// Helper method to determine if the hovered object qualifies as a sit place.
private:
	bool IsSitPlace(std::any obj);

	void SetCursorState(const std::wstring &texturePath, std::vector<Vector2*> &animation);

	static bool IsDuelAttackTarget(std::any hoveredObject);

public:
	void Update(GameTime *gameTime) override;
};
