#include "Singularity.h"
#include <algorithm>
#include <cmath>

namespace Singularity
{
	static const float kOrbitDegreesPerPixel = 0.4f;
	static const float kZoomStepPerWheelNotch = 0.9f;

	static std::string FileName(const std::string& path)
	{
		size_t slash = path.find_last_of("/\\");
		return slash == std::string::npos ? path : path.substr(slash + 1);
	}

	Singularity::Singularity(const ViewerOptions& options)
	{
		_window = std::make_unique<Window>(options.width, options.height, options.windowTitle);
		_camera = std::make_unique<Camera>(50.0f, _window->AspectRatio());
		_renderer = std::make_unique<Renderer>(options.resourceDir + "shader");
		_texture = std::make_unique<Texture>(options.texturePath);
		_scene.texturePath = options.texturePath;
		_panel = std::make_unique<ControlPanel>(*_window);
		SetModel(::Singularity::LoadModel(options.modelPath), options.modelPath);
	}

	void Singularity::SetModel(const MeshData& data, const std::string& path)
	{
		_mesh = std::make_unique<Mesh>(data);
		_scene.modelPath = path;
		_scene.vertexCount = _mesh->GetVertexCount();
		_scene.triangleCount = _mesh->GetTriangleCount();
		_scene.status = "Loaded " + FileName(path);
		_scene.statusIsError = false;

		if (!data.hasTexCoords && _settings.mode == ShadingMode::Textured)
			_settings.mode = ShadingMode::Smooth;

		if (data.hasTexCoords && !data.textureBytes.empty())
		{
			auto texture = std::make_unique<Texture>(data.textureBytes);
			if (texture->IsLoaded())
			{
				_texture = std::move(texture);
				_scene.texturePath = "(embedded in model)";
				_settings.mode = ShadingMode::Textured;
			}
		}
		else if (data.hasTexCoords && !data.texturePath.empty())
			LoadTexture(data.texturePath);

		FrameModel();
	}

	void Singularity::LoadModel(const std::string& path)
	{
		try
		{
			SetModel(::Singularity::LoadModel(path), path);
		}
		catch (const std::exception& e)
		{
			_scene.status = e.what();
			_scene.statusIsError = true;
		}
	}

	void Singularity::LoadTexture(const std::string& path)
	{
		auto texture = std::make_unique<Texture>(path);
		if (!texture->IsLoaded())
		{
			_scene.status = "Could not load texture \"" + path + "\"";
			_scene.statusIsError = true;
			return;
		}
		_texture = std::move(texture);
		_scene.texturePath = path;
		_scene.status = "Loaded " + FileName(path);
		_scene.statusIsError = false;
		_settings.mode = ShadingMode::Textured;
	}

	void Singularity::HandleDroppedFile(const std::string& path)
	{
		if (IsSupportedModel(path))
			LoadModel(path);
		else
			LoadTexture(path);
	}

	void Singularity::ApplyPanelActions(const PanelActions& actions)
	{
		if (actions.frameModel)
			FrameModel();
		if (actions.resetView)
			_camera->Reset();
		if (actions.loadModel)
			LoadModel(actions.path);
		if (actions.loadTexture)
			LoadTexture(actions.path);
	}

	void Singularity::FrameModel()
	{
		_camera->Frame(_mesh->GetCenter(), _mesh->GetRadius());
	}

	void Singularity::HandleCameraInput()
	{
		const Input& input = _window->GetInput();
		bool mouseFree = !_panel->WantsMouse();
		bool keyboardFree = !_panel->WantsKeyboard();

		bool shift = input.IsKeyDown(SDLK_LSHIFT) || input.IsKeyDown(SDLK_RSHIFT);
		bool left = input.IsMouseDown(MouseButton::Left);
		bool panning = input.IsMouseDown(MouseButton::Right) || input.IsMouseDown(MouseButton::Middle) || (left && shift);
		float dx = (float)input.MouseDeltaX();
		float dy = (float)input.MouseDeltaY();

		if (!mouseFree)
			left = panning = false;

		if (panning)
			_camera->Pan(dx, dy, (float)_window->PointHeight());
		else if (left)
			_camera->Orbit(-dx * kOrbitDegreesPerPixel, dy * kOrbitDegreesPerPixel);

		if (mouseFree && input.WheelDelta() != 0.0f)
			_camera->Zoom(std::pow(kZoomStepPerWheelNotch, input.WheelDelta()));

		if (keyboardFree && input.WasKeyPressed(SDLK_f))
			FrameModel();
		if (keyboardFree && input.WasKeyPressed(SDLK_r))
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

	void Singularity::HandleRenderInput(float deltaSeconds)
	{
		const Input& input = _window->GetInput();
		if (_panel->WantsKeyboard())
			return;

		if (input.WasKeyPressed(SDLK_h))
			_panel->ToggleVisible();

		if (input.WasKeyPressed(SDLK_1))
			_settings.mode = ShadingMode::Wireframe;
		if (input.WasKeyPressed(SDLK_2))
			_settings.mode = ShadingMode::Flat;
		if (input.WasKeyPressed(SDLK_3))
			_settings.mode = ShadingMode::Smooth;
		if (input.WasKeyPressed(SDLK_4))
			_settings.mode = ShadingMode::Textured;
		if (input.WasKeyPressed(SDLK_w))
			_settings.wireframeOverlay = !_settings.wireframeOverlay;

		const float degreesPerSecond = 90.0f;
		DirectionalLight& light = _settings.light;
		if (input.IsKeyDown(SDLK_LEFT))
			light.azimuth -= degreesPerSecond * deltaSeconds;
		if (input.IsKeyDown(SDLK_RIGHT))
			light.azimuth += degreesPerSecond * deltaSeconds;
		if (input.IsKeyDown(SDLK_UP))
			light.elevation = std::min(89.0f, light.elevation + degreesPerSecond * deltaSeconds);
		if (input.IsKeyDown(SDLK_DOWN))
			light.elevation = std::max(-89.0f, light.elevation - degreesPerSecond * deltaSeconds);
		if (input.WasKeyPressed(SDLK_LEFTBRACKET))
			light.intensity = std::max(0.0f, light.intensity - 0.1f);
		if (input.WasKeyPressed(SDLK_RIGHTBRACKET))
			light.intensity = std::min(4.0f, light.intensity + 0.1f);
	}

	void Singularity::Update(float deltaSeconds)
	{
		const Input& input = _window->GetInput();
		if (input.WasKeyPressed(SDLK_ESCAPE) && !_panel->WantsKeyboard())
			_window->Close();
		if (!input.DroppedFile().empty())
			HandleDroppedFile(input.DroppedFile());
		if (input.WasResized())
			_camera->SetAspectRatio(_window->AspectRatio());

		HandleCameraInput();
		HandleRenderInput(deltaSeconds);

		_panel->BeginFrame();
		ApplyPanelActions(_panel->Draw(_settings, _scene));

		const vec3& bg = _settings.backgroundColor;
		_window->Clear(bg.x, bg.y, bg.z, 1.0f);
		_renderer->Draw(*_mesh, *_texture, _transform, *_camera, _settings);
		_panel->Render();

		_window->Update();
	}
}
