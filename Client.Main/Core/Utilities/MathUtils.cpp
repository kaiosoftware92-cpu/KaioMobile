#include "MathUtils.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Core::Utilities
{

	Matrix *MathUtils::AngleMatrix(Vector3 *angles)
	{
		// Convert angles to radians
		float yaw = MathHelper::ToRadians(angles->Y);
		float pitch = MathHelper::ToRadians(angles->X);
		float roll = MathHelper::ToRadians(angles->Z);

		// Create rotation matrix
		Matrix *rotationMatrix = Matrix::CreateFromYawPitchRoll(yaw, pitch, roll);

		// Transpose the matrix only once
		return Matrix::Transpose(rotationMatrix);
	}

	float MathUtils::DotProduct(Vector3 *x, Vector3 *y)
	{
		return Vector3::Dot(x, y);
	}

	Vector3 *MathUtils::FaceNormalize(Vector3 *v1, Vector3 *v2, Vector3 *v3)
	{
		// Minimal optimization by eliminating intermediate variables
		float nx = (v2->Y - v1->Y) * (v3->Z - v1->Z) - (v3->Y - v1->Y) * (v2->Z - v1->Z);
		float ny = (v2->Z - v1->Z) * (v3->X - v1->X) - (v3->Z - v1->Z) * (v2->X - v1->X);
		float nz = (v2->X - v1->X) * (v3->Y - v1->Y) - (v3->X - v1->X) * (v2->Y - v1->Y);

		// Use LengthSquared to check for zero length
		float lengthSquared = nx * nx + ny * ny + nz * nz;
		if (lengthSquared == 0)
		{
			return Vector3::Zero;
		}

		float invLength = 1.0f / static_cast<float>(std::sqrt(lengthSquared));
		return new Vector3(nx * invLength, ny * invLength, nz * invLength);
	}

	Vector3 *MathUtils::VectorRotate(Vector3 *in1, Matrix *in2)
	{
		return new Vector3(in1->X * in2->M11 + in1->Y * in2->M21 + in1->Z * in2->M31, in1->X * in2->M12 + in1->Y * in2->M22 + in1->Z * in2->M32, in1->X * in2->M13 + in1->Y * in2->M23 + in1->Z * in2->M33);
	}

	Vector3 *MathUtils::VectorIRotate(Vector3 *in1, Matrix *in2)
	{
		return new Vector3(in1->X * in2->M11 + in1->Y * in2->M21 + in1->Z * in2->M31, in1->X * in2->M12 + in1->Y * in2->M22 + in1->Z * in2->M32, in1->X * in2->M13 + in1->Y * in2->M23 + in1->Z * in2->M33);
	}

	Quaternion *MathUtils::AngleQuaternion(Vector3 *angles)
	{
		float halfRoll = angles->Z * 0.5f;
		float halfYaw = angles->Y * 0.5f;
		float halfPitch = angles->X * 0.5f;

		float sr = static_cast<float>(std::sin(halfPitch));
		float cr = static_cast<float>(std::cos(halfPitch));
		float sp = static_cast<float>(std::sin(halfYaw));
		float cp = static_cast<float>(std::cos(halfYaw));
		float sy = static_cast<float>(std::sin(halfRoll));
		float cy = static_cast<float>(std::cos(halfRoll));

		float x = sr * cp * cy - cr * sp * sy;
		float y = cr * sp * cy + sr * cp * sy;
		float z = cr * cp * sy - sr * sp * cy;
		float w = cr * cp * cy + sr * sp * sy;

		return new Quaternion(x, y, z, w);
	}
}
