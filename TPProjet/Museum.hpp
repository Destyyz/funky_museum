#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glimac/glm.hpp>
#include "Programs.hpp"
#include <vector>

void renderFloor(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const MuseumProgram& museumProgram, float floor_depth);

void renderWall(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const MuseumProgram& museumProgram, glm::vec3 offset);

void renderWalls(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const MuseumProgram& museumProgram, float floor_depth, float wall_height);
