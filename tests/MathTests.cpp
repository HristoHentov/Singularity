// Minimal self-contained tests for the math library. Run with `ctest`.
#include <cmath>
#include <cstdio>
#include "Maths/Math.h"

using namespace Singularity::Maths;

static int failures = 0;

static bool Near(float a, float b, float eps = 1e-4f) { return std::fabs(a - b) <= eps; }

static void Check(bool ok, const char* what, int line)
{
	if (!ok)
	{
		std::printf("FAIL line %d: %s\n", line, what);
		++failures;
	}
}
#define CHECK(expr) Check((expr), #expr, __LINE__)

static bool NearVec(const vec4& v, float x, float y, float z, float w)
{
	return Near(v.x, x) && Near(v.y, y) && Near(v.z, z) && Near(v.w, w);
}

int main()
{
	// vec3 basics
	vec3 x(1, 0, 0), y(0, 1, 0);
	vec3 z = x.Cross(y);
	CHECK(Near(z.x, 0) && Near(z.y, 0) && Near(z.z, 1));
	CHECK(Near(vec3(3, 4, 0).Magnitude(), 5));
	CHECK(Near(vec3(0, 0, 9).Normalize().z, 1));

	// identity * v == v
	CHECK(NearVec(mat4::identity() * vec4(1, 2, 3, 1), 1, 2, 3, 1));

	// translation moves points but not directions
	mat4 t = mat4::Translate(vec3(5, -2, 1));
	CHECK(NearVec(t * vec4(1, 1, 1, 1), 6, -1, 2, 1));
	CHECK(NearVec(t * vec4(1, 1, 1, 0), 1, 1, 1, 0));

	// scale
	CHECK(NearVec(mat4::Scale(vec3(2, 3, 4)) * vec4(1, 1, 1, 1), 2, 3, 4, 1));

	// 90 degrees about +Y takes +X to -Z (right-handed)
	CHECK(NearVec(mat4::Rotate(90.0f, vec3(0, 1, 0)) * vec4(1, 0, 0, 0), 0, 0, -1, 0));
	// 90 degrees about +Z takes +X to +Y
	CHECK(NearVec(mat4::Rotate(90.0f, vec3(0, 0, 1)) * vec4(1, 0, 0, 0), 0, 1, 0, 0));
	// rotating about an arbitrary unit axis leaves the axis unchanged
	vec3 axis = vec3(1, 1, 1).Normalize();
	CHECK(NearVec(mat4::Rotate(37.0f, axis) * vec4(axis.x, axis.y, axis.z, 0), axis.x, axis.y, axis.z, 0));

	// matrix product applies right-hand side first: (T * S) p == T(S(p))
	mat4 ts = mat4::Translate(vec3(1, 0, 0)) * mat4::Scale(vec3(2, 2, 2));
	CHECK(NearVec(ts * vec4(1, 1, 1, 1), 3, 2, 2, 1));

	// LookAt: camera at (0,0,5) looking at the origin; the origin lands 5 units down -Z,
	// and a point to the world's right stays on the camera's right.
	mat4 view = mat4::LookAt(vec3(0, 0, 5), vec3(0, 0, 0), vec3(0, 1, 0));
	CHECK(NearVec(view * vec4(0, 0, 0, 1), 0, 0, -5, 1));
	CHECK(NearVec(view * vec4(1, 0, 0, 1), 1, 0, -5, 1));
	// Camera at (0,0,-3) looking towards +Z sees world +X on its left.
	mat4 back = mat4::LookAt(vec3(0, 0, -3), vec3(0, 0, 0), vec3(0, 1, 0));
	CHECK(NearVec(back * vec4(1, 0, 0, 1), -1, 0, -3, 1));

	// Perspective: a point on the near plane maps to NDC depth -1, far plane to +1.
	mat4 p = mat4::Perspective(90.0f, 1.0f, 1.0f, 10.0f);
	vec4 nearPoint = p * vec4(0, 0, -1, 1);
	vec4 farPoint = p * vec4(0, 0, -10, 1);
	CHECK(Near(nearPoint.z / nearPoint.w, -1));
	CHECK(Near(farPoint.z / farPoint.w, 1));

	if (failures == 0)
		std::printf("All math tests passed.\n");
	return failures == 0 ? 0 : 1;
}
