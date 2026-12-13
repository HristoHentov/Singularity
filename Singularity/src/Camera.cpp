#include "Camera.h"
#include <algorithm>
#include <cmath>

namespace Singularity
{
	static const float kDegToRad = 3.14159265358979323846f / 180.0f;
	static const float kDefaultYaw = 30.0f;
	static const float kDefaultPitch = 20.0f;
	static const float kMaxPitch = 89.0f;

	Camera::Camera(float fovDegrees, float aspect)
		: _fov(fovDegrees), _aspect(aspect),
		_target(0, 0, 0), _distance(3.0f), _yaw(kDefaultYaw), _pitch(kDefaultPitch),
		_homeTarget(0, 0, 0), _homeDistance(3.0f), _sceneRadius(1.0f)
	{
	}

	void Camera::Orbit(float deltaYaw, float deltaPitch)
	{
		_yaw = std::fmod(_yaw + deltaYaw, 360.0f);
		_pitch = std::max(-kMaxPitch, std::min(kMaxPitch, _pitch + deltaPitch));
	}

	void Camera::Pan(float deltaX, float deltaY, float viewportHeight)
	{
		if (viewportHeight <= 0.0f)
			return;

		float worldPerPixel = 2.0f * _distance * std::tan(0.5f * _fov * kDegToRad) / viewportHeight;
		vec3 right = GetRight();
		vec3 up = GetUp();
		float dx = -deltaX * worldPerPixel;
		float dy = deltaY * worldPerPixel;
		_target = _target + vec3(right.x * dx + up.x * dy, right.y * dx + up.y * dy, right.z * dx + up.z * dy);
	}

	void Camera::Zoom(float factor)
	{
		float minDistance = _sceneRadius * 0.05f;
		float maxDistance = _sceneRadius * 100.0f;
		_distance = std::max(minDistance, std::min(maxDistance, _distance * factor));
	}

	void Camera::Frame(const vec3& center, float radius)
	{
		_sceneRadius = radius > 0.0f ? radius : 1.0f;
		float halfFov = 0.5f * _fov * kDegToRad;
		if (_aspect < 1.0f)
			halfFov = std::atan(std::tan(halfFov) * _aspect);
		_homeTarget = center;
		_homeDistance = 1.15f * _sceneRadius / std::sin(halfFov);
		Reset();
	}

	void Camera::Reset()
	{
		_target = _homeTarget;
		_distance = _homeDistance;
		_yaw = kDefaultYaw;
		_pitch = kDefaultPitch;
	}

	vec3 Camera::GetPosition() const
	{
		float yaw = _yaw * kDegToRad;
		float pitch = _pitch * kDegToRad;
		vec3 offset(std::cos(pitch) * std::sin(yaw), std::sin(pitch), std::cos(pitch) * std::cos(yaw));
		return vec3(_target.x + offset.x * _distance, _target.y + offset.y * _distance, _target.z + offset.z * _distance);
	}

	vec3 Camera::GetRight() const
	{
		float yaw = _yaw * kDegToRad;
		return vec3(std::cos(yaw), 0.0f, -std::sin(yaw));
	}

	vec3 Camera::GetUp() const
	{
		vec3 forward = (_target - GetPosition()).Normalize();
		return GetRight().Cross(forward).Normalize();
	}

	mat4 Camera::GetView() const
	{
		return mat4::LookAt(GetPosition(), _target, GetUp());
	}

	mat4 Camera::GetProjection() const
	{
		float nearPlane = std::max(_distance - 2.0f * _sceneRadius, _distance * 0.01f);
		float farPlane = _distance + 4.0f * _sceneRadius;
		return mat4::Perspective(_fov, _aspect, nearPlane, farPlane);
	}
}
