#include "GameSceneUiPreloadController.h"
#include "../GameScene.h"
#include "../../MuGame.h"
#include "../../Controllers/TaskScheduler.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Helpers;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Scenes
{

	GameSceneUiPreloadController::GameSceneUiPreloadController(GameScene *scene, ILogger *logger) : _scene(scene), _logger(logger)
	{
	}

	Task *GameSceneUiPreloadController::StartPreloadAsync()
	{
		return PreloadCommonUIAssetsAsync();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task PreloadCommonUIAssetsAsync()
	Task *GameSceneUiPreloadController::PreloadCommonUIAssetsAsync()
	{
		try
		{
			_logger == nullptr ? nullptr : _logger->LogInformation(L"Starting UI asset pre-loading...");

			auto texturePaths = std::unordered_set<std::wstring>(StringComparer::OrdinalIgnoreCase);
			for (auto control : EnumerateUiControls())
			{
				not_Keyword *IUiTexturePreloadable = dynamic_cast<not_Keyword*>(control);
				if (IUiTexturePreloadable != nullptr preloadable)
				{
					continue;
				}

				auto paths = preloadable::GetPreloadTexturePaths();
				if (paths == nullptr)
				{
					continue;
				}

				for (auto path : *paths)
				{
					if (!StringHelper::isEmptyOrWhiteSpace(path))
					{
						texturePaths.insert(path);
					}
				}
			}

			if (texturePaths.empty())
			{
				_logger == nullptr ? nullptr : _logger->LogInformation(L"No UI textures registered for pre-loading.");
				return;
			}

			for (auto assetPath : texturePaths)
			{
				auto path = assetPath;
				MuGame::getTaskScheduler()->QueueTask(async[&] ()
				{
					try
					{
						await TextureLoader::getInstance()->Prepare(path);
						_ = TextureLoader::getInstance()->GetTexture2D(path);
					}
					catch (const std::runtime_error &ex)
					{
						_logger == nullptr ? nullptr : _logger->LogTrace(ex, L"Failed to pre-load UI asset: {Asset}", path);
					}
				}, Controllers::TaskScheduler::Priority::Low);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				await Task::Delay(10);
			}

			_logger == nullptr ? nullptr : _logger->LogInformation(L"UI asset pre-loading completed. {Count} assets queued for background loading.", texturePaths.size());
		}
		catch (const std::runtime_error &ex)
		{
			_logger == nullptr ? nullptr : _logger->LogWarning(ex, L"Error during UI asset pre-loading (non-critical).");
		}
	}

	std::vector<GameControl*> GameSceneUiPreloadController::EnumerateUiControls()
	{
		auto rootControls = _scene->getControls() == nullptr ? std::vector<std::any>() : _scene->getControls()->ToArray();
		if (rootControls.empty() || rootControls.empty())
		{
//C# TO C++ CONVERTER TODO TASK: C++ does not have an equivalent to the C# 'yield' keyword:
			yield break;
		}

		auto stack = std::stack<GameControl*>(rootControls);
		while (stack.size() > 0)
		{
			auto current = stack.pop();
//C# TO C++ CONVERTER TODO TASK: C++ does not have an equivalent to the C# 'yield' keyword:
			yield return current;

			auto children = current->getControls() == nullptr ? std::vector<std::any>() : current->getControls()->ToArray();
			if (children.empty() || children.empty())
			{
				continue;
			}

			for (int i = 0; i < children.size(); i++)
			{
				stack.push(children[i]);
			}
		}
	}
}
