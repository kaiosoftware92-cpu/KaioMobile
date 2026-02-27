#include "PopupFieldDialog.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Controls::UI
{

const std::vector<std::wstring> PopupFieldDialog::s_popupTextureSuffixes = {L"01",L"02",L"03",L"04",L"05",L"06",L"07",L"08",L"09"};

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *PopupFieldDialog::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await DialogControl::Load();

		auto windowName = L"popupfield";

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_cornerTopLeftTexture = await TextureLoader::getInstance()->PrepareAndGetTexture(StringHelper::formatSimple(L"Interface/GFx/{0}01.ozd", windowName));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_topLineTexture = await TextureLoader::getInstance()->PrepareAndGetTexture(StringHelper::formatSimple(L"Interface/GFx/{0}02.ozd", windowName));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_cornerTopRightTexture = await TextureLoader::getInstance()->PrepareAndGetTexture(StringHelper::formatSimple(L"Interface/GFx/{0}03.ozd", windowName));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_leftLineTexture = await TextureLoader::getInstance()->PrepareAndGetTexture(StringHelper::formatSimple(L"Interface/GFx/{0}04.ozd", windowName));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_backgroundTexture = await TextureLoader::getInstance()->PrepareAndGetTexture(StringHelper::formatSimple(L"Interface/GFx/{0}05.ozd", windowName));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_rightLineTexture = await TextureLoader::getInstance()->PrepareAndGetTexture(StringHelper::formatSimple(L"Interface/GFx/{0}06.ozd", windowName));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_cornerBottomLeftTexture = await TextureLoader::getInstance()->PrepareAndGetTexture(StringHelper::formatSimple(L"Interface/GFx/{0}07.ozd", windowName));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_bottomLineTexture = await TextureLoader::getInstance()->PrepareAndGetTexture(StringHelper::formatSimple(L"Interface/GFx/{0}08.ozd", windowName));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_cornerBottomRightTexture = await TextureLoader::getInstance()->PrepareAndGetTexture(StringHelper::formatSimple(L"Interface/GFx/{0}09.ozd", windowName));

		_useFallbackFrame = _cornerTopLeftTexture == nullptr || _topLineTexture == nullptr || _cornerTopRightTexture == nullptr || _leftLineTexture == nullptr || _backgroundTexture == nullptr || _rightLineTexture == nullptr || _cornerBottomLeftTexture == nullptr || _bottomLineTexture == nullptr || _cornerBottomRightTexture == nullptr;
		if (_useFallbackFrame)
		{
			_logger == nullptr ? nullptr : _logger->LogWarning(L"PopupFieldDialog frame textures missing. Using fallback flat background.");
		}
	}

	std::vector<std::wstring> PopupFieldDialog::GetPreloadTexturePaths()
	{
		const std::wstring basePath = L"Interface/GFx/popupfield";
		for (int i = 0; i < s_popupTextureSuffixes.size(); i++)
		{
//C# TO C++ CONVERTER TODO TASK: C++ does not have an equivalent to the C# 'yield' keyword:
			yield return basePath + s_popupTextureSuffixes[i] + L".ozd";
		}
	}

	void PopupFieldDialog::Update(GameTime *gameTime)
	{
		DialogControl::Update(gameTime);
	}

	void PopupFieldDialog::Draw(GameTime *gameTime)
	{
		if (getStatus() != GameControlStatus::Ready || !getVisible())
		{
			return;
		}

		auto sprite = GraphicsManager::getInstance()->getSprite();
		auto rect = getDisplayRectangle();

		if (_useFallbackFrame)
		{
			auto bgColor = new Color(0, 0, 0, 200);
			sprite->Draw(GraphicsManager::getInstance()->getPixel(), rect, bgColor);

			auto borderColor = new Color(255, 255, 255, 160);
			Rectangle tempVar(rect->X, rect->Y, rect->Width, 2);
			sprite->Draw(GraphicsManager::getInstance()->getPixel(), &tempVar, borderColor);
			Rectangle tempVar2(rect->X, rect->Bottom - 2, rect->Width, 2);
			sprite->Draw(GraphicsManager::getInstance()->getPixel(), &tempVar2, borderColor);
			Rectangle tempVar3(rect->X, rect->Y, 2, rect->Height);
			sprite->Draw(GraphicsManager::getInstance()->getPixel(), &tempVar3, borderColor);
			Rectangle tempVar4(rect->Right - 2, rect->Y, 2, rect->Height);
			sprite->Draw(GraphicsManager::getInstance()->getPixel(), &tempVar4, borderColor);

//C# TO C++ CONVERTER TODO TASK: A 'delete borderColor' statement was not added since borderColor was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete bgColor' statement was not added since bgColor was passed to a method or constructor. Handle memory management manually.
		}
		else
		{
			Rectangle tempVar5(rect->X, rect->Y, _cornerTopLeftTexture->Width, _cornerTopLeftTexture->Height);
			sprite->Draw(_cornerTopLeftTexture, &tempVar5, Color::White);
			Rectangle tempVar6(rect->X + rect->Width - _cornerTopRightTexture->Width, rect->Y, _cornerTopRightTexture->Width, _cornerTopRightTexture->Height);
			sprite->Draw(_cornerTopRightTexture, &tempVar6, Color::White);
			Rectangle tempVar7(rect->X, rect->Y + rect->Height - _cornerBottomLeftTexture->Height, _cornerBottomLeftTexture->Width, _cornerBottomLeftTexture->Height);
			sprite->Draw(_cornerBottomLeftTexture, &tempVar7, Color::White);
			Rectangle tempVar8(rect->X + rect->Width - _cornerBottomRightTexture->Width, rect->Y + rect->Height - _cornerBottomRightTexture->Height, _cornerBottomRightTexture->Width, _cornerBottomRightTexture->Height);
			sprite->Draw(_cornerBottomRightTexture, &tempVar8, Color::White);

			Rectangle tempVar9(rect->X + _cornerTopLeftTexture->Width, rect->Y, rect->Width - _cornerTopLeftTexture->Width - _cornerTopRightTexture->Width, _topLineTexture->Height);
			sprite->Draw(_topLineTexture, &tempVar9, Color::White);
			Rectangle tempVar10(rect->X + _cornerBottomLeftTexture->Width, rect->Y + rect->Height - _bottomLineTexture->Height, rect->Width - _cornerBottomLeftTexture->Width - _cornerBottomRightTexture->Width, _bottomLineTexture->Height);
			sprite->Draw(_bottomLineTexture, &tempVar10, Color::White);
			Rectangle tempVar11(rect->X, rect->Y + _cornerTopLeftTexture->Height, _leftLineTexture->Width, rect->Height - _cornerTopLeftTexture->Height - _cornerBottomLeftTexture->Height);
			sprite->Draw(_leftLineTexture, &tempVar11, Color::White);
			Rectangle tempVar12(rect->X + rect->Width - _rightLineTexture->Width, rect->Y + _cornerTopRightTexture->Height, _rightLineTexture->Width, rect->Height - _cornerTopRightTexture->Height - _cornerBottomRightTexture->Height);
			sprite->Draw(_rightLineTexture, &tempVar12, Color::White);

			Rectangle tempVar13(rect->X + _leftLineTexture->Width, rect->Y + _topLineTexture->Height, rect->Width - _leftLineTexture->Width - _rightLineTexture->Width, rect->Height - _topLineTexture->Height - _bottomLineTexture->Height);
			sprite->Draw(_backgroundTexture, &tempVar13, Color::White);
		}

		DialogControl::Draw(gameTime);
	}
}
