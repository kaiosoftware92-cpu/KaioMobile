#pragma once

#include <mutex>
#include "tangible_event.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Graphics
{
	class Camera
	{
	private:
		static Camera *Instance;
		Matrix *View;
		Matrix *Projection;

		// Static Properties
	public:
		virtual ~Camera()
		{
			delete _position;
			delete _target;
			delete _frustum;
		}

		static Camera *getInstance();

		// Fields
	private:
		float _aspectRatio = 1.4f;
		float _fov = 35.0f;
		float _viewNear = 10.0f; // Increased from 1f to improve depth precision
		float _viewFar = 1800.0f;
		Vector3 *_position = Vector3::Zero;
		Vector3 *_target = Vector3::Zero;
		BoundingFrustum *const _frustum = new BoundingFrustum(Matrix::Identity);

		// Throttle CameraMoved events to avoid flooding subscribers during rapid camera updates
		long long _lastCameraMovedTimeMs = 0;
		static constexpr int CAMERA_MOVED_COOLDOWN_MS = 300; // milliseconds
		std::mutex _cameraMovedLock;

		// Public Properties
	public:
		float getAspectRatio() const;
		void setAspectRatio(float value);

		float getFOV() const;
		void setFOV(float value);

		float getViewNear() const;
		void setViewNear(float value);

		float getViewFar() const;
		void setViewFar(float value);

		Vector3 *getPosition() const;
		void setPosition(Vector3 *value);

		Vector3 *getTarget() const;
		void setTarget(Vector3 *value);

		Matrix *getView() const;
		void setView(Matrix *value);
		Matrix *getProjection() const;
		void setProjection(Matrix *value);
		BoundingFrustum *getFrustum() const;

		// Events
		TangibleEvent<EventHandler> *CameraMoved = new TangibleEvent<EventHandler>();

		// Constructors
	private:
		Camera();

		// Public Methods
	public:
		void ForceUpdate();

		// Private Methods
	private:
		void UpdateProjection();

		void UpdateView();

		void UpdateFrustum();

		/// <summary>
		/// Raises the CameraMoved event but limits firing to once every CAMERA_MOVED_COOLDOWN_MS milliseconds.
		/// </summary>
		void RaiseCameraMovedThrottled();
	};
}
