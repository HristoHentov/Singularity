#pragma once
#include <string>
#include "../Graphics/RenderSettings.h"
#include "../Graphics/Window.h"

namespace Singularity
{
	struct SceneInfo
	{
		std::string modelPath;
		std::string texturePath;
		unsigned int vertexCount = 0;
		unsigned int triangleCount = 0;
		std::string status;
		bool statusIsError = false;
	};

	struct PanelActions
	{
		bool frameModel = false;
		bool resetView = false;
		bool loadModel = false;
		bool loadTexture = false;
		std::string path;
	};

	class ControlPanel
	{
	public:
		explicit ControlPanel(Window& window);
		~ControlPanel();

		void BeginFrame();
		PanelActions Draw(RenderSettings& settings, const SceneInfo& scene);
		void Render();

		void ToggleVisible() { _visible = !_visible; }
		bool WantsMouse() const;
		bool WantsKeyboard() const;

		ControlPanel(const ControlPanel&) = delete;
		ControlPanel& operator=(const ControlPanel&) = delete;

	private:
		char _modelPathBuffer[1024] = {};
		char _texturePathBuffer[1024] = {};
		bool _visible = true;
	};
}
