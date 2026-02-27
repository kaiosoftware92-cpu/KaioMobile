#include "VertexPositionColorNormalTexture.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Graphics
{

	TerrainVertexPositionColorNormalTexture::TerrainVertexPositionColorNormalTexture(Vector3 *position, Color *color, Vector3 *normal, Vector2 *texCoord)
	{
		Position = position;
		Color = color;
		Normal = normal;
		TextureCoordinate = texCoord;
	}

TerrainVertexPositionColorNormalTexture::VertexDeclaration *const VertexDeclaration = new VertexDeclaration(new VertexElement(0, VertexElementFormat::Vector3, VertexElementUsage::Position, 0), new VertexElement(12, VertexElementFormat::Color, VertexElementUsage::Color, 0), new VertexElement(16, VertexElementFormat::Vector3, VertexElementUsage::Normal, 0), new VertexElement(28, VertexElementFormat::Vector2, VertexElementUsage::TextureCoordinate, 0));

	VertexDeclaration *TerrainVertexPositionColorNormalTexture::getVertexDeclaration() const
	{
		return VertexDeclaration;
	}
}
