#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glimac/glm.hpp>
#include "Programs.hpp"
#include <vector>

using namespace glimac;

void renderSkybox(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const Skybox& skybox, GLuint skyboxTexture);