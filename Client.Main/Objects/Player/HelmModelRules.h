#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>
#include "stringhelper.h"

using namespace Client::Data::BMD;

namespace Client::Main::Objects::Player
{
	class HelmModelRules final
	{
		// Helms where the shell mesh is index 1 (and therefore base head must stay visible).
	private:
		static readonly std::unordered_set<std::wstring> BaseHeadHelmNames = new(StringComparer::OrdinalIgnoreCase)
		{
			L"HelmMale01", L"HelmMale03", L"HelmElf01", L"HelmElf02", L"HelmElf03", L"HelmElf04"
		}

		// Explicit overrides for shell mesh indices. Value = mesh index for the helmet shell.
		static readonly std::unordered_map<std::wstring, int> ShellMeshIndexOverrides = new(StringComparer::OrdinalIgnoreCase)
		{
			// Classic mesh-1 shells (no face mesh inside)
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
//ORIGINAL LINE: ["HelmMale01"] = 1, ["HelmMale03"] = 1, ["HelmElf01"] = 1, ["HelmElf02"] = 1, ["HelmElf03"] = 1, ["HelmElf04"] = 1, ["HelmMale25"] = 1,
			= 1, [L"HelmMale03"] = 1, [L"HelmElf01"] = 1, [L"HelmElf02"] = 1, [L"HelmElf03"] = 1, [L"HelmElf04"] = 1, [L"HelmMale25"] = 1,
		}

		/// <summary>
		/// Returns true if this helm should keep the base head visible (face lives outside the helm).
		/// </summary>
	public:
		static bool RequiresBaseHead(const std::wstring &helmPath, BMD *model);

		/// <summary>
		/// Returns the mesh index where the helmet shell lives for item material application.
		/// </summary>
		static int GetHelmetShellMeshIndex(const std::wstring &modelName);

	private:
		static bool IsBaseHeadHelm(const std::wstring &candidate);

		static std::wstring GetModelNameCandidate(const std::wstring &helmPath, BMD *model);

		static std::wstring GetFileNameWithoutExtension(const std::wstring &pathOrName);
	};
}
