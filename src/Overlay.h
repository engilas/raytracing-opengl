#pragma once

#include "SMAA_Builder.h"

struct GLFWwindow;
class SceneManager;

// what the F1 menu can change
struct RenderSettings
{
	// applied instantly
	bool vsync = false;
	bool pause_animation = false;
	bool smaa = true;
	int smaa_preset = ULTRA;     // SMAA_PRESET

	// baked into rt.frag, change rebuilds the shader
	bool shadows = true;
	bool fresnel = true;
	int reflect_depth = 5;
};

// settings menu (Dear ImGui), F1
class Overlay
{
public:
	void init(GLFWwindow* window, float ui_scale);
	void shutdown();

	// every frame before scene rendering
	void build(bool visible, RenderSettings& settings, SceneManager& camera, int width, int height);
	// after scene rendering, before swap
	void render();
};
