#include "BMDTextureMesh.h"
#include "BMDTextureVertex.h"
#include "BMDTextureNormal.h"
#include "BMDTexCoord.h"
#include "BMDTriangle.h"

namespace Client::Data::BMD
{

	std::vector<BMDTextureVertex> BMDTextureMesh::getVertices() const
	{
		return Vertices;
	}

	void BMDTextureMesh::setVertices(const std::vector<BMDTextureVertex> &value)
	{
		Vertices = value;
	}

	std::vector<BMDTextureNormal> BMDTextureMesh::getNormals() const
	{
		return Normals;
	}

	void BMDTextureMesh::setNormals(const std::vector<BMDTextureNormal> &value)
	{
		Normals = value;
	}

	std::vector<BMDTexCoord> BMDTextureMesh::getTexCoords() const
	{
		return TexCoords;
	}

	void BMDTextureMesh::setTexCoords(const std::vector<BMDTexCoord> &value)
	{
		TexCoords = value;
	}

	std::vector<BMDTriangle> BMDTextureMesh::getTriangles() const
	{
		return Triangles;
	}

	void BMDTextureMesh::setTriangles(const std::vector<BMDTriangle> &value)
	{
		Triangles = value;
	}

	short BMDTextureMesh::getTexture() const
	{
		return Texture;
	}

	void BMDTextureMesh::setTexture(short value)
	{
		Texture = value;
	}

	std::wstring BMDTextureMesh::getTexturePath() const
	{
		return TexturePath;
	}

	void BMDTextureMesh::setTexturePath(const std::wstring &value)
	{
		TexturePath = value;
	}

	std::wstring BMDTextureMesh::getBlendingMode() const
	{
		return BlendingMode;
	}

	void BMDTextureMesh::setBlendingMode(const std::wstring &value)
	{
		BlendingMode = value;
	}
}
