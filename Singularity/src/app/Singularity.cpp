#include "Singularity.h"
#include <cmath>

namespace Singularity
{
	static const float kOrbitDegreesPerPixel = 0.4f;
	static const float kZoomStepPerWheelNotch = 0.9f;

	Singularity::Singularity(const ViewerOptions& options)
	{
		_window = std::make_unique<Window>(options.width, options.height, options.windowTitle);
		_camera = std::make_unique<Camera>(50.0f, _window->AspectRatio());
		_shader = std::make_unique<Shader>(options.resourceDir + "shader");
		_texture = std::make_unique<Texture>(options.texturePath);
		_mesh = std::make_unique<Mesh>(options.modelPath);
		FrameModel();
	}

	void Singularity::FrameModel()
	{
		_camera->Frame(_mesh->GetCenter(), _mesh->GetRadius());
	}

	void Singularity::HandleCameraInput()
	{
		const Input& input = _window->GetInput();

		bool shift = input.IsKeyDown(SDLK_LSHIFT) || input.IsKeyDown(SDLK_RSHIFT);
		bool left = input.IsMouseDown(MouseButton::Left);
		bool panning = input.IsMouseDown(MouseButton::Right) || input.IsMouseDown(MouseButton::Middle) || (left && shift);
		float dx = (float)input.MouseDeltaX();
		float dy = (float)input.MouseDeltaY();

		if (panning)
			_camera->Pan(dx, dy, (float)_window->PointHeight());
		else if (left)
			_camera->Orbit(-dx * kOrbitDegreesPerPixel, dy * kOrbitDegreesPerPixel);

		if (input.WheelDelta() != 0.0f)
			_camera->Zoom(std::pow(kZoomStepPerWheelNotch, input.WheelDelta()));

		if (input.WasKeyPressed(SDLK_f))
			FrameModel();
		if (input.WasKeyPressed(SDLK_r))
			_camera->Reset();
	}

	void Singularity::Run()
	{
		Uint64 previous = SDL_GetPerformanceCounter();
		const double frequency = (double)SDL_GetPerformanceFrequency();

		while (!_window->IsClosed())
		{
			Uint64 now = SDL_GetPerformanceCounter();
			float deltaSeconds = (float)((now - previous) / frequency);
			previous = now;

			Update(deltaSeconds);
		}
	}

	void Singularity::Update(float deltaSeconds)
	{
		(void)deltaSeconds;
		const Input& input = _window->GetInput();
		if (input.WasKeyPressed(SDLK_ESCAPE))
			_window->Close();
		if (input.WasResized())
			_camera->SetAspectRatio(_window->AspectRatio());

		HandleCameraInput();

		_window->Clear(0.08f, 0.08f, 0.12f, 1.0f);

		_shader->Bind();
		_texture->Bind(0);
		_shader->Update(_transform, *_camera);
		_mesh->Draw();

		_window->Update();
	}
}
