#pragma once

using namespace Client::Data::BMD;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Content
{
	/// <summary>
	/// Allows objects to procedurally deform skinned vertices during buffer generation.
	/// </summary>
	class IVertexDeformer
	{
	public:
		virtual Vector3 *DeformVertex(BMDTextureVertex const vertex, Vector3 *const transformedPosition) = 0;
	};
}

