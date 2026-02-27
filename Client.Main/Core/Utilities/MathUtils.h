#pragma once

#include <cmath>

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Core::Utilities
{
	class MathUtils final
	{
	public:
		static Matrix *AngleMatrix(Vector3 *angles);

		static float DotProduct(Vector3 *x, Vector3 *y);

		static Vector3 *FaceNormalize(Vector3 *v1, Vector3 *v2, Vector3 *v3);

		static Vector3 *VectorRotate(Vector3 *in1, Matrix *in2);

		static Vector3 *VectorIRotate(Vector3 *in1, Matrix *in2);

		static Quaternion *AngleQuaternion(Vector3 *angles);
	};
}
