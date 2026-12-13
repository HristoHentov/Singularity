#include "ControlPanel.h"
#include <cstring>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl2.h>

namespace Singularity
{
	static bool ColorEdit(const char* label, vec3& color)
	{
		return ImGui::ColorEdit3(label, &color.x);
	}

	static std::string FileName(const std::string& path)
	{
		size_t slash = path.find_last_of("/\\");
		return slash == std::string::npos ? path : path.substr(slash + 1);
	}

	ControlPanel::ControlPanel(Window& window)
	{
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		io.IniFilename = nullptr;
		ImGui::StyleColorsDark();

		ImGui_ImplSDL2_InitForOpenGL(window.Handle(), window.Context());
		ImGui_ImplOpenGL3_Init("#version 330 core");

		window.SetEventHook([](const SDL_Event& event) { ImGui_ImplSDL2_ProcessEvent(&event); });
	}

	ControlPanel::~ControlPanel()
	{
		ImGui_ImplOpenGL3_Shutdown();
		ImGui_ImplSDL2_Shutdown();
		ImGui::DestroyContext();
	}

	void ControlPanel::BeginFrame()
	{
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplSDL2_NewFrame();
		ImGui::NewFrame();
	}

	PanelActions ControlPanel::Draw(RenderSettings& settings, const SceneInfo& scene)
	{
		PanelActions actions;

		if (!_visible)
			return actions;

		ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
		ImGui::Begin("Singularity", &_visible, ImGuiWindowFlags_AlwaysAutoResize);
		ImGui::PushItemWidth(220.0f);

		if (ImGui::CollapsingHeader("Model", ImGuiTreeNodeFlags_DefaultOpen))
		{
			ImGui::TextUnformatted(FileName(scene.modelPath).c_str());
			if (ImGui::IsItemHovered())
				ImGui::SetTooltip("%s", scene.modelPath.c_str());
			ImGui::Text("%u vertices, %u triangles", scene.vertexCount, scene.triangleCount);

			ImGui::InputTextWithHint("##model", "path/to/model (.obj .stl .ply .gltf .glb)", _modelPathBuffer, sizeof(_modelPathBuffer));
			ImGui::SameLine();
			if (ImGui::Button("Open model") && _modelPathBuffer[0])
			{
				actions.loadModel = true;
				actions.path = _modelPathBuffer;
			}

			ImGui::InputTextWithHint("##texture", "path/to/texture.png", _texturePathBuffer, sizeof(_texturePathBuffer));
			ImGui::SameLine();
			if (ImGui::Button("Open texture") && _texturePathBuffer[0])
			{
				actions.loadTexture = true;
				actions.path = _texturePathBuffer;
			}
			ImGui::TextDisabled("Or drop a model or image onto the window.");

			if (!scene.status.empty())
			{
				ImVec4 color = scene.statusIsError ? ImVec4(1.0f, 0.45f, 0.4f, 1.0f) : ImVec4(0.6f, 0.9f, 0.6f, 1.0f);
				ImGui::PushStyleColor(ImGuiCol_Text, color);
				ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 360.0f);
				ImGui::TextUnformatted(scene.status.c_str());
				ImGui::PopTextWrapPos();
				ImGui::PopStyleColor();
			}
		}

		if (ImGui::CollapsingHeader("Display", ImGuiTreeNodeFlags_DefaultOpen))
		{
			int mode = static_cast<int>(settings.mode);
			ImGui::RadioButton("Wireframe", &mode, static_cast<int>(ShadingMode::Wireframe)); ImGui::SameLine();
			ImGui::RadioButton("Flat", &mode, static_cast<int>(ShadingMode::Flat)); ImGui::SameLine();
			ImGui::RadioButton("Smooth", &mode, static_cast<int>(ShadingMode::Smooth)); ImGui::SameLine();
			ImGui::RadioButton("Textured", &mode, static_cast<int>(ShadingMode::Textured));
			settings.mode = static_cast<ShadingMode>(mode);

			if (settings.mode == ShadingMode::Wireframe)
				ColorEdit("Line color", settings.wireframeColor);
			else
			{
				ImGui::Checkbox("Wireframe overlay", &settings.wireframeOverlay);
				if (settings.wireframeOverlay)
					ColorEdit("Overlay color", settings.overlayColor);
			}
			ColorEdit("Background", settings.backgroundColor);
		}

		if (ImGui::CollapsingHeader("Light", ImGuiTreeNodeFlags_DefaultOpen))
		{
			DirectionalLight& light = settings.light;
			ImGui::SliderFloat("Azimuth", &light.azimuth, -180.0f, 180.0f, "%.0f deg");
			ImGui::SliderFloat("Elevation", &light.elevation, -89.0f, 89.0f, "%.0f deg");
			ColorEdit("Color", light.color);
			ImGui::SliderFloat("Intensity", &light.intensity, 0.0f, 4.0f);
			ImGui::SliderFloat("Ambient", &light.ambient, 0.0f, 1.0f);
			if (ImGui::Button("Reset light"))
				light = DirectionalLight();
		}

		if (ImGui::CollapsingHeader("Material"))
		{
			Material& material = settings.material;
			ColorEdit("Base color", material.baseColor);
			ImGui::SliderFloat("Specular", &material.specularStrength, 0.0f, 2.0f);
			ImGui::SliderFloat("Shininess", &material.shininess, 1.0f, 256.0f, "%.0f", ImGuiSliderFlags_Logarithmic);
		}

		if (ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen))
		{
			if (ImGui::Button("Frame model (F)"))
				actions.frameModel = true;
			ImGui::SameLine();
			if (ImGui::Button("Reset view (R)"))
				actions.resetView = true;
			ImGui::TextDisabled("Left drag orbit, right drag pan, wheel zoom");
		}

		ImGui::Separator();
		ImGui::TextDisabled("%.0f FPS  |  H hides this panel", ImGui::GetIO().Framerate);

		ImGui::PopItemWidth();
		ImGui::End();
		return actions;
	}

	void ControlPanel::Render()
	{
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
	}

	bool ControlPanel::WantsMouse() const
	{
		return ImGui::GetIO().WantCaptureMouse;
	}

	bool ControlPanel::WantsKeyboard() const
	{
		return ImGui::GetIO().WantTextInput;
	}
}
