#pragma once

#include "DynamicLayoutControl.h"
#include "../TextureControl.h"
#include <string>
#include <vector>
#include <algorithm>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::Game { class DrawEntry; }
namespace Client::Main::Controls { class GameControl; }
namespace Client::Main::Controls::UI { class UIControl; }
namespace Client::Main::Controls::UI::Game { class LayoutInfo; }

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game::Hud;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Scenes;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Game
{
	class MainControl : public DynamicLayoutControl
	{
		// Resource paths
	public:
		virtual ~MainControl()
		{
			delete _hp;
			delete _mp;
			delete _lastControlsSnapshot;
		}

	protected:
		std::wstring getLayoutJsonResource() const override;
		std::wstring getTextureRectJsonResource() const override;
		std::wstring getDefaultTexturePath() const override;

		// UI components
	private:
		MainHPControl *const _hp;
		MainMPControl *const _mp;
		int _hoveredHudElements = 0;

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<DrawEntry> _drawEntries = new();
		std::vector<DrawEntry> _drawEntries = std::vector<DrawEntry>();
		IReadOnlyList<GameControl*> *_lastControlsSnapshot = Array::Empty<GameControl*>();
		int _lastControlsRenderOrderHash = 0;

	public:
		MainControl(CharacterState *state);

		void Update(GameTime *gameTime) override;

	private:
		static int GetRenderOrder(GameControl *control);

		void EnsureDrawEntries(IReadOnlyList<GameControl*> *snapshot);

	public:
		void Draw(GameTime *gameTime) override;

	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: private readonly struct DrawEntry
		class DrawEntry
		{
		private:
			GameControl *Control;
			int RenderOrder = 0;
			int Index = 0;
			bool IsTexture = false;

		public:
			GameControl *getControl() const;
			int getRenderOrder() const;
			int getIndex() const;
			bool getIsTexture() const;

			DrawEntry(GameControl *control, int renderOrder, int index);

			DrawEntry() = default;
		};

	private:
		class DrawEntryComparer final : public IComparer<DrawEntry>
		{
		public:
			static DrawEntryComparer *const Instance;

			int Compare(DrawEntry x, DrawEntry y) override;
		};

	private:
		UIControl *CreateHudButton(LayoutInfo *info);

	private:
		class HudTextureButton final : public TextureControl
		{
		public:
			HudTextureButton();

			void Update(GameTime *gameTime) override;
		};
	};
}
