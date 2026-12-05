#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include "shader.h"
#include "utils.h"
#include "SMAA_Builder.h"

struct rt_defines;

class GLWrapper
{
public:
	GLWrapper(int width, int height, bool fullScreen);
	GLWrapper(bool fullScreen);
	~GLWrapper();

	int getWidth();
	int getHeight();
	GLuint getProgramId();

	bool init_window();
	void init_shaders(rt_defines& defines); // can be called again to rebuild with new defines
	void set_skybox(unsigned int textureId);

	void stop();
	void enable_SMAA(SMAA_PRESET preset);
	void set_SMAA(bool enabled, SMAA_PRESET preset); // runtime switch

	GLFWwindow* window;

	void draw();
	static GLuint load_cubemap(std::vector<std::string> faces, bool genMipmap = false);
	GLuint load_texture(int texNum, const char* name, const char* uniformName, GLuint wrapMode = GL_REPEAT);
	void init_buffer(GLuint* ubo, const char* name, int bindingPoint, size_t size, void* data);
	static void update_buffer(GLuint ubo, size_t size, void* data);

private:
	Shader shader, edgeShader, blendShader, neighborhoodShader;
	GLuint skyboxTex = 0, areaTex = 0, searchTex = 0;
	GLuint quadVAO = 0, quadVBO = 0;
	GLuint fboColor = 0, fboTexColor = 0, fboEdge = 0, fboTexEdge = 0, fboBlend = 0, fboTexBlend = 0;
	std::vector<GLuint> textures;

	// to restore after shader rebuild
	std::vector<std::pair<std::string, int>> samplerUnits;   // sampler -> texture unit
	std::vector<std::pair<std::string, int>> uniformBlocks;  // block -> binding point

	void build_SMAA_shaders();
	void apply_bindings();

	int width;
	int height;

	bool fullScreen = true;
	bool useCustomResolution = false;
	bool SMAA_enabled = false;
	SMAA_PRESET SMAA_preset = ULTRA;

	void gen_framebuffer(GLuint* fbo, GLuint* fboTex, GLenum internalFormat, GLenum format) const;
	
	static GLuint load_texture(char const* path, GLuint wrapMode = GL_REPEAT);
	static std::string to_string(glm::vec3 v);
};

