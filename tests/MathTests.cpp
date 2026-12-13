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
	vec3 x(1, 0, 0), y(0, 1, 0);
	vec3 z = x.Cross(y);
	CHECK(Near(z.x, 0) && Near(z.y, 0) && Near(z.z, 1));
	CHECK(Near(vec3(3, 4, 0).Magnitude(), 5));
	CHECK(Near(vec3(0, 0, 9).Normalize().z, 1));

	CHECK(NearVec(mat4::identity() * vec4(1, 2, 3, 1), 1, 2, 3, 1));

	mat4 t = mat4::Translate(vec3(5, -2, 1));
	CHECK(NearVec(t * vec4(1, 1, 1, 1), 6, -1, 2, 1));
	CHECK(NearVec(t * vec4(1, 1, 1, 0), 1, 1, 1, 0));

	CHECK(NearVec(mat4::Scale(vec3(2, 3, 4)) * vec4(1, 1, 1, 1), 2, 3, 4, 1));

	CHECK(NearVec(mat4::Rotate(90.0f, vec3(0, 1, 0)) * vec4(1, 0, 0, 0), 0, 0, -1, 0));
	CHECK(NearVec(mat4::Rotate(90.0f, vec3(0, 0, 1)) * vec4(1, 0, 0, 0), 0, 1, 0, 0));
	vec3 axis = vec3(1, 1, 1).Normalize();
	CHECK(NearVec(mat4::Rotate(37.0f, axis) * vec4(axis.x, axis.y, axis.z, 0), axis.x, axis.y, axis.z, 0));

	mat4 ts = mat4::Translate(vec3(1, 0, 0)) * mat4::Scale(vec3(2, 2, 2));
	CHECK(NearVec(ts * vec4(1, 1, 1, 1), 3, 2, 2, 1));

	mat4 view = mat4::LookAt(vec3(0, 0, 5), vec3(0, 0, 0), vec3(0, 1, 0));
	CHECK(NearVec(view * vec4(0, 0, 0, 1), 0, 0, -5, 1));
	CHECK(NearVec(view * vec4(1, 0, 0, 1), 1, 0, -5, 1));
	mat4 back = mat4::LookAt(vec3(0, 0, -3), vec3(0, 0, 0), vec3(0, 1, 0));
	CHECK(NearVec(back * vec4(1, 0, 0, 1), -1, 0, -3, 1));

	mat4 p = mat4::Perspective(90.0f, 1.0f, 1.0f, 10.0f);
	vec4 nearPoint = p * vec4(0, 0, -1, 1);
	vec4 farPoint = p * vec4(0, 0, -10, 1);
	CHECK(Near(nearPoint.z / nearPoint.w, -1));
	CHECK(Near(farPoint.z / farPoint.w, 1));

	mat4 m = mat4::Translate(vec3(1, -2, 3)) * mat4::Rotate(33.0f, vec3(0, 1, 0)) * mat4::Scale(vec3(2, 3, 0.5f));
	mat4 shouldBeIdentity = m * m.Inverse();
	bool identityOk = true;
	for (int i = 0; i < 16; i++)
		identityOk = identityOk && Near(shouldBeIdentity.elements[i], (i % 5 == 0) ? 1.0f : 0.0f);
	CHECK(identityOk);

	mat4 tr = m.Transpose();
	CHECK(Near(tr.elements[1 + 0 * 4], m.elements[0 + 1 * 4]) && Near(tr.elements[3 + 2 * 4], m.elements[2 + 3 * 4]));

	if (failures == 0)
		std::printf("All math tests passed.\n");
	return failures == 0 ? 0 : 1;
}
