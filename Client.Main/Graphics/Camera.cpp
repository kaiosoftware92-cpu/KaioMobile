#include "Camera.h"
#include "../Constants.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Graphics
{

Camera *Camera::Instance = new Camera();

	Camera *Camera::getInstance()
	{
		return Instance;
	}

	float Camera::getAspectRatio() const
	{
		return _aspectRatio;
	}

	void Camera::setAspectRatio(float value)
	{
		if (_aspectRatio != value)
		{
			_aspectRatio = value;
			UpdateProjection();
		}
	}

	float Camera::getFOV() const
	{
		return _fov;
	}

	void Camera::setFOV(float value)
	{
		if (_fov != value)
		{
			_fov = value;
			UpdateProjection();
		}
	}

	float Camera::getViewNear() const
	{
		return _viewNear;
	}

	void Camera::setViewNear(float value)
	{
		if (_viewNear != value)
		{
			_viewNear = value;
			UpdateProjection();
		}
	}

	float Camera::getViewFar() const
	{
		return _viewFar;
	}

	void Camera::setViewFar(float value)
	{
		if (_viewFar != value)
		{
			_viewFar = value;
			UpdateProjection();
		}
	}

	Vector3 *Camera::getPosition() const
	{
		return _position;
	}

	void Camera::setPosition(Vector3 *value)
	{
		if (_position != value)
		{
			_position = value;
			UpdateView();
		}
	}

	Vector3 *Camera::getTarget() const
	{
		return _target;
	}

	void Camera::setTarget(Vector3 *value)
	{
		if (_target != value)
		{
			_target = value;
			UpdateView();
		}
	}

	Matrix *Camera::getView() const
	{
		return View;
	}

	void Camera::setView(Matrix *value)
	{
		View = value;
	}

	Matrix *Camera::getProjection() const
	{
		return Projection;
	}

	void Camera::setProjection(Matrix *value)
	{
		Projection = value;
	}

	BoundingFrustum *Camera::getFrustum() const
	{
		return _frustum;
	}

	Camera::Camera()
	{
		UpdateProjection();
		UpdateView();
	}

	void Camera::ForceUpdate()
	{
		UpdateProjection();
		UpdateView();
		UpdateFrustum();
	}

	void Camera::UpdateProjection()
	{
		setProjection(Matrix::CreatePerspectiveFieldOfView(MathHelper::ToRadians(_fov), _aspectRatio, _viewNear, _viewFar + Constants::MAX_CAMERA_DISTANCE));

		UpdateFrustum();
		RaiseCameraMovedThrottled();
	}

	void Camera::UpdateView()
	{
		Vector3 *cameraDirection = Vector3::Normalize(getTarget() - getPosition());
		Vector3 *cameraRight = Vector3::Cross(cameraDirection, Vector3::UnitZ);
		auto cameraUp = Vector3::Cross(cameraRight, cameraDirection);

		setView(Matrix::CreateLookAt(getPosition(), getTarget(), cameraUp));

		UpdateFrustum();
		RaiseCameraMovedThrottled();
	}

	void Camera::UpdateFrustum()
	{
		_frustum->Matrix = getView() * getProjection();
	}

	void Camera::RaiseCameraMovedThrottled()
	{
		long long nowMs = Stopwatch::GetTimestamp() * 1000 / Stopwatch::Frequency;
		{
			std::scoped_lock<std::mutex> lock(_cameraMovedLock);
			if (nowMs - _lastCameraMovedTimeMs >= CAMERA_MOVED_COOLDOWN_MS)
			{
				_lastCameraMovedTimeMs = nowMs;
				CameraMoved +== nullptr ? nullptr : CameraMoved::Invoke(this, EventArgs::Empty);
			}
		}
	}
}
