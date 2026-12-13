#pragma once
#include <memory>
#include <string>
#include "../Graphics/Window.h"
#include "../Graphics/Renderer.h"
#include "../Graphics/RenderSettings.h"
#include "../Graphics/Texture.h"
#include "../Graphics/Mesh.h"
#include "../Loaders/ModelLoader.h"
#include "../Camera.h"
#include "../Transform.h"
#include "../UI/ControlPanel.h"

namespace Singularity
{
	struct ViewerOptions
	{
		std::string windowTitle = "Singularity " SINGULARITY_VERSION;
		int width = 1280;
		int height = 720;
		std::string modelPath;
		std::string texturePath;
		std::string resourceDir;
	};

	class Singularity
	{
	public:
		explicit Singularity(const ViewerOptions& options);
		void Run();

	private:
		void Update(float deltaSeconds);
		void HandleCameraInput();
		void HandleRenderInput(float deltaSeconds);
		void FrameModel();
		void SetModel(const MeshData& data, const std::string& path);
		void LoadModel(const std::string& path);
		void LoadTexture(const std::string& path);
		void HandleDroppedFile(const std::string& path);
		void ApplyPanelActions(const PanelActions& actions);

		std::unique_ptr<Window> _window;
		std::unique_ptr<Renderer> _renderer;
		std::unique_ptr<Texture> _texture;
		std::unique_ptr<Camera> _camera;
		std::unique_ptr<Mesh> _mesh;
		std::unique_ptr<ControlPanel> _panel;
		SceneInfo _scene;

		Transform _transform;
		RenderSettings _settings;
	};
}
