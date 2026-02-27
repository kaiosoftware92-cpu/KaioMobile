#pragma once

#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::BMD { class BMDTextureMesh; }
namespace Client::Data::BMD { class BMDTextureBone; }
namespace Client::Data::BMD { class BMDTextureAction; }

namespace Client::Data::BMD
{
	class BMD
	{
	private:
		unsigned char Version = 0x0C;
		std::wstring Name = std::wstring::Empty;
		std::vector<BMDTextureMesh*> Meshes = [];
		std::vector<BMDTextureBone*> Bones = [];
		std::vector<BMDTextureAction*> Actions = [];

	public:
		unsigned char getVersion() const;
		void setVersion(unsigned char value);
		std::wstring getName() const;
		void setName(const std::wstring &value);

		std::vector<BMDTextureMesh*> getMeshes() const;
		void setMeshes(const std::vector<BMDTextureMesh*> &value);
		std::vector<BMDTextureBone*> getBones() const;
		void setBones(const std::vector<BMDTextureBone*> &value);
		std::vector<BMDTextureAction*> getActions() const;
		void setActions(const std::vector<BMDTextureAction*> &value);
	};
}
