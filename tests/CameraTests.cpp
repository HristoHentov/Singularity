#include <cmath>
#include <cstdio>
#include "Camera.h"

using namespace Singularity;

static int failures = 0;
static bool Near(float a, float b, float eps = 1e-3f) { return std::fabs(a - b) <= eps; }
static void Check(bool ok, const char* what, int line)
{
	if (!ok) { std::printf("FAIL line %d: %s\n", line, what); ++failures; }
}
#define CHECK(expr) Check((expr), #expr, __LINE__)

static float Dist(const vec3& a, const vec3& b) { return (a - b).Magnitude(); }

int main()
{
	Camera camera(60.0f, 1.0f);

	camera.Frame(vec3(1, 2, 3), 2.0f);
	CHECK(Near(camera.GetTarget().x, 1) && Near(camera.GetTarget().y, 2) && Near(camera.GetTarget().z, 3));
	CHECK(camera.GetDistance() >= 2.0f / std::sin(30.0f * 3.14159265f / 180.0f));
	CHECK(Near(Dist(camera.GetPosition(), camera.GetTarget()), camera.GetDistance()));

	vec4 clip = camera.GetViewProjection() * vec4(1, 2, 3, 1);
	CHECK(Near(clip.x / clip.w, 0) && Near(clip.y / clip.w, 0));
	CHECK(clip.z / clip.w > -1.0f && clip.z / clip.w < 1.0f);

	camera.Orbit(123.0f, 500.0f);
	CHECK(Near(Dist(camera.GetPosition(), camera.GetTarget()), camera.GetDistance()));
	CHECK(camera.GetPitch() < 90.0f && camera.GetPitch() > 80.0f);
	camera.Orbit(0.0f, -1000.0f);
	CHECK(camera.GetPitch() > -90.0f && camera.GetPitch() < -80.0f);

	vec3 right = camera.GetRight(), up = camera.GetUp();
	vec3 forward = (camera.GetTarget() - camera.GetPosition()).Normalize();
	CHECK(Near(right.Magnitude(), 1) && Near(up.Magnitude(), 1));
	CHECK(Near(right.x * up.x + right.y * up.y + right.z * up.z, 0));
	CHECK(Near(right.x * forward.x + right.y * forward.y + right.z * forward.z, 0));

	camera.Reset();
	vec3 before = camera.GetTarget();
	camera.Pan(100.0f, 0.0f, 500.0f);
	vec3 moved = camera.GetTarget() - before;
	vec3 viewDir = (camera.GetTarget() - camera.GetPosition()).Normalize();
	CHECK(moved.Magnitude() > 0.0f);
	CHECK(Near(moved.x * viewDir.x + moved.y * viewDir.y + moved.z * viewDir.z, 0));
	vec3 r = camera.GetRight();
	CHECK(moved.x * r.x + moved.y * r.y + moved.z * r.z < 0.0f);

	camera.Reset();
	float d = camera.GetDistance();
	camera.Zoom(0.5f);
	CHECK(Near(camera.GetDistance(), d * 0.5f));
	for (int i = 0; i < 100; ++i) camera.Zoom(0.5f);
	CHECK(camera.GetDistance() > 0.0f);
	for (int i = 0; i < 100; ++i) camera.Zoom(2.0f);
	CHECK(camera.GetDistance() <= 2.0f * 100.0f + 1e-3f);

	camera.Reset();
	CHECK(Near(camera.GetDistance(), d));
	CHECK(Near(camera.GetTarget().x, 1));

	if (failures == 0)
		std::printf("All camera tests passed.\n");
	return failures == 0 ? 0 : 1;
}
