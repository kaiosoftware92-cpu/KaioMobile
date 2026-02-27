#include "HelmModelRules.h"

using namespace Client::Data::BMD;

namespace Client::Main::Objects::Player
{

	bool HelmModelRules::RequiresBaseHead(const std::wstring &helmPath, BMD *model)
	{
		auto candidate = GetModelNameCandidate(helmPath, model);
		if (StringHelper::isEmptyOrWhiteSpace(candidate))
		{
			return false;
		}

		return IsBaseHeadHelm(candidate);
	}

	int HelmModelRules::GetHelmetShellMeshIndex(const std::wstring &modelName)
	{
		auto candidate = GetFileNameWithoutExtension(modelName);

		std::any index;
		if (ShellMeshIndexOverrides::TryGetValue(candidate, index))
		{
			return index;
		}

		if (candidate.StartsWith(L"new_helm", StringComparison::OrdinalIgnoreCase))
		{
			return 1;
		}

		// Default shell on mesh 0.
		return 0;
	}

	bool HelmModelRules::IsBaseHeadHelm(const std::wstring &candidate)
	{
		if (StringHelper::isEmptyOrWhiteSpace(candidate))
		{
			return false;
		}

		if (BaseHeadHelmNames->Contains(candidate))
		{
			return true;
		}

		// Lucky Item helms: new_helmXX under LuckyItem/<id>/
		if (candidate.StartsWith(L"new_helm", StringComparison::OrdinalIgnoreCase))
		{
			return true;
		}

		return false;
	}

	std::wstring HelmModelRules::GetModelNameCandidate(const std::wstring &helmPath, BMD *model)
	{
		auto candidate = GetFileNameWithoutExtension(helmPath);
		if (!StringHelper::isEmptyOrWhiteSpace(candidate))
		{
			return candidate;
		}

		if (model == nullptr)
		{
			return L"";
		}

		std::wstring tempVar = model.getName();
		auto name = (tempVar != nullptr) ? tempVar : L"";
		candidate = GetFileNameWithoutExtension(name);
		return StringHelper::isEmptyOrWhiteSpace(candidate) ? name : candidate;
	}

	std::wstring HelmModelRules::GetFileNameWithoutExtension(const std::wstring &pathOrName)
	{
		if (StringHelper::isEmptyOrWhiteSpace(pathOrName))
		{
			return L"";
		}

		auto fileName = Path::GetFileNameWithoutExtension(pathOrName);
		return StringHelper::isEmptyOrWhiteSpace(fileName) ? pathOrName : fileName;
	}
}
