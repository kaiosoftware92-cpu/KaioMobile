#include "PlayerIdlePoseProvider.h"
#include "BMDLoader.h"

using namespace Client::Data::BMD;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Content
{

std::vector<Matrix*> PlayerIdlePoseProvider::_idleBoneMatrices;
bool PlayerIdlePoseProvider::_isLoaded = false;
bool PlayerIdlePoseProvider::_isLoading = false;

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public static async Task EnsureLoadedAsync()
	Task *PlayerIdlePoseProvider::EnsureLoadedAsync()
	{
		if (_isLoaded)
		{
			return;
		}

		{
			std::scoped_lock<std::mutex> lock(_loadLock);
			if (_isLoaded || _isLoading)
			{
				return;
			}
			_isLoading = true;
		}

		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			auto playerBmd = await BMDLoader::getInstance()->Prepare(L"Player/Player.bmd");
			if (playerBmd != nullptr)
			{
				_idleBoneMatrices = BuildIdlePoseBoneMatrices(playerBmd, IdleActionIndex, IdleFrame);
				_isLoaded = true;
			}
		}
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the exception 'finally' clause:
		finally
		{
			_isLoading = false;
		}
	}

	std::vector<Matrix*> PlayerIdlePoseProvider::GetIdleBoneMatrices()
	{
		if (!_isLoaded || _idleBoneMatrices.empty())
		{
			return std::vector<Matrix*>();
		}

		return _idleBoneMatrices;
	}

	bool PlayerIdlePoseProvider::getIsLoaded()
	{
		return _isLoaded;
	}

	std::vector<Matrix*> PlayerIdlePoseProvider::BuildIdlePoseBoneMatrices(BMD *bmd, int actionIndex, int frame)
	{
		if (bmd == nullptr ? nullptr : bmd->getBones().empty() || bmd->getBones().empty())
		{
			return Array::Empty<Matrix*>();
		}

		auto bones = bmd->getBones();
		auto result = std::vector<Matrix*>(bones.size());

		// Get the action for animation data
		BMDTextureAction *action = nullptr;
		if (!bmd->getActions().empty() && actionIndex >= 0 && actionIndex < bmd->getActions().size())
		{
			action = bmd->getActions()[actionIndex];
		}

		for (int i = 0; i < bones.size(); i++)
		{
			auto bone = bones[i];
			Matrix *local = Matrix::Identity;

			if (bone != nullptr && bone != BMDTextureBone::Dummy)
			{
				// Try to get animation data from the action
				if (action != nullptr && !bone->getMatrixes().empty() && bone->getMatrixes().size() > 0)
				{
					auto boneMatrix = bone->getMatrixes()[0];

					// Get position for this frame
					System::Numerics::Vector3 position = System::Numerics::Vector3::Zero;
					if (!boneMatrix.Position.empty() && boneMatrix.Position.size() > 0)
					{
						int posFrame = std::min(frame, boneMatrix.Position.size() - 1);
						position = boneMatrix.Position[posFrame];
					}

					// Get rotation for this frame
					System::Numerics::Quaternion rotation = System::Numerics::Quaternion::Identity;
					if (!boneMatrix.Quaternion.empty() && boneMatrix.Quaternion.size() > 0)
					{
						int rotFrame = std::min(frame, boneMatrix.Quaternion.size() - 1);
						rotation = boneMatrix.Quaternion[rotFrame];
					}

					// Build local transform
					local = Matrix::CreateFromQuaternion(ToXna(rotation));
					local->Translation = ToXna(position);
				}
			}

			// Combine with parent
			if (bone != nullptr && bone->getParent() >= 0 && bone->getParent() < result.size())
			{
				result[i] = local * result[bone->getParent()];
			}
			else
			{
				result[i] = local;
			}
		}

		return result;
	}

	Vector3 *PlayerIdlePoseProvider::ToXna(System::Numerics::Vector3 v)
	{
		return new Vector3(v.X, v.Y, v.Z);
	}

	Quaternion *PlayerIdlePoseProvider::ToXna(System::Numerics::Quaternion q)
	{
		return new Quaternion(q.X, q.Y, q.Z, q.W);
	}
}
