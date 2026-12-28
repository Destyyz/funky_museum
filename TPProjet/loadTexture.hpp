#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glimac/glm.hpp>
#include <glimac/FilePath.hpp>
#include <glimac/Image.hpp>

GLuint loadTexture(const glimac::FilePath &path, bool repeat);

GLuint loadCubeMap(const std::vector<glimac::FilePath>& faces);