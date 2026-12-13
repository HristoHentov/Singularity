#include "Camera.h"

namespace Singularity {
	Camera::Camera(const vec3& pos, float fov, float aspect, float near, float far)
		: _position(pos), _forward(0, 0, 1), _up(0, 1, 0), _fov(fov), _near(near), _far(far)
	{
		_perspective = mat4::Perspective(fov, aspect, near, far);
	}

	void Camera::Update(const vec3& pos)
	{
		_position = pos;
	}

	void Camera::SetAspectRatio(float aspect)
	{
		_perspective = mat4::Perspective(_fov, aspect, _near, _far);
	}
}
