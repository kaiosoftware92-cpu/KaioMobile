#pragma once

#include "DialogControl.h"
#include "IUiTexturePreloadable.h"
#include "../../MuGame.h"
#include <string>
#include <vector>
#include "stringhelper.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Controls::UI
{
	class PopupFieldDialog : public DialogControl, public IUiTexturePreloadable
	{
	private:
		Texture2D *_cornerTopLeftTexture;
		Texture2D *_topLineTexture;
		Texture2D *_cornerTopRightTexture;
		Texture2D *_leftLineTexture;
		Texture2D *_backgroundTexture;
		Texture2D *_rightLineTexture;
		Texture2D *_cornerBottomLeftTexture;
		Texture2D *_bottomLineTexture;
		Texture2D *_cornerBottomRightTexture;
		bool _useFallbackFrame = false;
		ILogger *const _logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<PopupFieldDialog*>();
		static const std::vector<std::wstring> s_popupTextureSuffixes;

	public:
		virtual ~PopupFieldDialog()
		{
			delete _cornerTopLeftTexture;
			delete _topLineTexture;
			delete _cornerTopRightTexture;
			delete _leftLineTexture;
			delete _backgroundTexture;
			delete _rightLineTexture;
			delete _cornerBottomLeftTexture;
			delete _bottomLineTexture;
			delete _cornerBottomRightTexture;
			delete _logger;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		std::vector<std::wstring> GetPreloadTexturePaths() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;
	};
}
