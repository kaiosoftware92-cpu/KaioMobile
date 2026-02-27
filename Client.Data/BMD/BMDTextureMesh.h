#pragma once

#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::BMD { class BMDTextureVertex; }
namespace Client::Data::BMD { class BMDTextureNormal; }
namespace Client::Data::BMD { class BMDTexCoord; }
namespace Client::Data::BMD { class BMDTriangle; }

namespace Client::Data::BMD
{
	class BMDTextureMesh
	{
	private:
		std::vector<BMDTextureVertex> Vertices = [];
		std::vector<BMDTextureNormal> Normals = [];
		std::vector<BMDTexCoord> TexCoords = [];
		std::vector<BMDTriangle> Triangles = [];
		short Texture = 0;
		std::wstring TexturePath = std::wstring::Empty;
		std::wstring BlendingMode;

	public:
		std::vector<BMDTextureVertex> getVertices() const;
		void setVertices(const std::vector<BMDTextureVertex> &value);
		std::vector<BMDTextureNormal> getNormals() const;
		void setNormals(const std::vector<BMDTextureNormal> &value);
		std::vector<BMDTexCoord> getTexCoords() const;
		void setTexCoords(const std::vector<BMDTexCoord> &value);
		std::vector<BMDTriangle> getTriangles() const;
		void setTriangles(const std::vector<BMDTriangle> &value);
		short getTexture() const;
		void setTexture(short value);
		std::wstring getTexturePath() const;
		void setTexturePath(const std::wstring &value);

		//for custom blending from json
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public string? BlendingMode {get;set;}
		std::wstring getBlendingMode() const;
		void setBlendingMode(const std::wstring &value);
	};
}
