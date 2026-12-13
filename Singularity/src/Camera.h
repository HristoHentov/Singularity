#pragma once
#include "Maths/Math.h"

namespace Singularity
{
	using namespace Maths;

	class Camera
	{
	public:
		Camera(float fovDegrees, float aspect);

		void Orbit(float deltaYaw, float deltaPitch);
		void Pan(float deltaX, float deltaY, float viewportHeight);
		void Zoom(float factor);

		void Frame(const vec3& center, float radius);
		void Reset();

		void SetAspectRatio(float aspect) { _aspect = aspect; }

		mat4 GetView() const;
		mat4 GetProjection() const;
		mat4 GetViewProjection() const { return GetProjection() * GetView(); }

		vec3 GetPosition() const;
		vec3 GetRight() const;
		vec3 GetUp() const;
		const vec3& GetTarget() const { return _target; }
		float GetDistance() const { return _distance; }
		float GetYaw() const { return _yaw; }
		float GetPitch() const { return _pitch; }

	private:
		float _fov;
		float _aspect;

		vec3 _target;
		float _distance;
		float _yaw;
		float _pitch;

		vec3 _homeTarget;
		float _homeDistance;
		float _sceneRadius;
	};
}
