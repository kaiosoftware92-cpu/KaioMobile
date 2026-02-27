#pragma once

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Graphics
{
	/// <summary>
	/// Vertex layout that carries position, baked color, normal, and texture coordinates.
	/// Matches the input expected by DynamicLighting.fx.
	/// </summary>
	class TerrainVertexPositionColorNormalTexture : public IVertexType
	{
	public:
		Vector3 *Position;
		Color *Color;
		Vector3 *Normal;
		Vector2 *TextureCoordinate;

		virtual ~TerrainVertexPositionColorNormalTexture()
		{
			delete Position;
			delete Color;
			delete Normal;
			delete TextureCoordinate;
		}

		TerrainVertexPositionColorNormalTexture(Vector3 *position, Color *color, Vector3 *normal, Vector2 *texCoord);

		static VertexDeclaration *const VertexDeclaration;

		VertexDeclaration *getVertexDeclaration() const override;

		TerrainVertexPositionColorNormalTexture() = default;
	};
}
