#include "Singularity.h"

namespace Singularity
{
	Singularity::Singularity(const ViewerOptions& options)
		: _spinDegrees(0.0f)
	{
		_window = std::make_unique<Window>(options.width, options.height, options.windowTitle);
		_camera = std::make_unique<Camera>(vec3(0.0f, 0.0f, -3.0f), 70.0f, _window->AspectRatio(), 0.01f, 1000.0f);
		_shader = std::make_unique<Shader>(options.resourceDir + "shader");
		_texture = std::make_unique<Texture>(options.texturePath);
		_mesh = std::make_unique<Mesh>(options.modelPath);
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
		const Input& input = _window->GetInput();
		if (input.WasKeyPressed(SDLK_ESCAPE))
			_window->Close();
		if (input.WasResized())
			_camera->SetAspectRatio(_window->AspectRatio());

		// Slow turntable spin until the orbit camera lands.
		_spinDegrees += 30.0f * deltaSeconds;
		_transform.GetRot().y = _spinDegrees;

		_window->Clear(0.08f, 0.08f, 0.12f, 1.0f);

		_shader->Bind();
		_texture->Bind(0);
		_shader->Update(_transform, *_camera);
		_mesh->Draw();

		_window->Update();
	}
}
