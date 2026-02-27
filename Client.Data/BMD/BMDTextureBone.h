#pragma once

#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::BMD { class BMDBoneMatrix; }

namespace Client::Data::BMD
{
	class BMDTextureBone
	{
	private:
		std::wstring Name = std::wstring::Empty;
		short Parent = 0;
		std::vector<BMDBoneMatrix> Matrixes = [];

	public:
		static BMDTextureBone Dummy = new()
		{
			setName(L"Dummy")
		}

		std::wstring getName() const;
		void setName(const std::wstring &value);
		short getParent() const;
		void setParent(short value);
		std::vector<BMDBoneMatrix> getMatrixes() const;
		void setMatrixes(const std::vector<BMDBoneMatrix> &value);
	};
}
