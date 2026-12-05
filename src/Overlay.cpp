#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Overlay.h"
#include "SceneManager.h"
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

void Overlay::init(GLFWwindow* window, float ui_scale)
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.IniFilename = nullptr; // don't write imgui.ini next to the exe

	ImGui::StyleColorsDark();
	ImGuiStyle& style = ImGui::GetStyle();
	style.ScaleAllSizes(ui_scale);
	style.FontScaleMain = ui_scale;
	style.WindowRounding = 6.0f * ui_scale;
	style.Colors[ImGuiCol_WindowBg].w = 0.85f;

	// true: chains to SceneManager's input callbacks
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");
}

void Overlay::shutdown()
{
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}

void Overlay::build(bool visible, RenderSettings& s, SceneManager& camera, int width, int height)
{
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();

	if (!visible)
		return;

	ImGui::SetNextWindowPos(ImVec2(16, 16), ImGuiCond_FirstUseEver);
	ImGui::Begin("Settings (F1)", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

	const ImGuiIO& io = ImGui::GetIO();
	ImGui::Text("%.0f FPS  (%.2f ms)", io.Framerate, 1000.0f / io.Framerate);
	ImGui::TextDisabled("%d x %d", width, height);

	if (ImGui::CollapsingHeader("Display", ImGuiTreeNodeFlags_DefaultOpen))
	{
		ImGui::Checkbox("VSync", &s.vsync);
		ImGui::Checkbox("SMAA", &s.smaa);
		// disabled, not hidden: no layout jump
		ImGui::BeginDisabled(!s.smaa);
		const char* presets[] = { "Low", "Medium", "High", "Ultra" };
		ImGui::SetNextItemWidth(ImGui::GetFontSize() * 8);
		ImGui::Combo("SMAA preset", &s.smaa_preset, presets, IM_ARRAYSIZE(presets));
		ImGui::EndDisabled();
	}

	if (ImGui::CollapsingHeader("Ray tracing", ImGuiTreeNodeFlags_DefaultOpen))
	{
		ImGui::TextDisabled("changes recompile the shader");
		ImGui::Checkbox("Shadows", &s.shadows);
		ImGui::Checkbox("Fresnel", &s.fresnel);
		ImGui::SetNextItemWidth(ImGui::GetFontSize() * 8);
		ImGui::SliderInt("Reflection depth", &s.reflect_depth, 1, 10);
	}

	if (ImGui::CollapsingHeader("Camera & scene", ImGuiTreeNodeFlags_DefaultOpen))
	{
		ImGui::SetNextItemWidth(ImGui::GetFontSize() * 8);
		ImGui::SliderFloat("Move speed", &camera.move_speed, 0.5f, 30.0f, "%.1f", ImGuiSliderFlags_Logarithmic);
		ImGui::SetNextItemWidth(ImGui::GetFontSize() * 8);
		ImGui::SliderFloat("Mouse sensitivity", &camera.mouse_sensitivity, 0.01f, 0.3f, "%.2f");
		ImGui::Checkbox("Pause animation", &s.pause_animation);
	}

	ImGui::Separator();
	ImGui::TextDisabled("F1 / Esc - close menu");
	ImGui::End();
}

void Overlay::render()
{
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
