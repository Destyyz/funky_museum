#pragma once
#include "LightManager.hpp"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glimac/glm.hpp>
#include "Programs.hpp"
#include "LightManager.hpp"
#include <vector>
#include <iostream>

struct Wall{
    glm::vec3 position;
    glm::vec3 scale;
};

struct Floor{
    glm::vec3 position;
    glm::vec3 scale;
};

constexpr float WALL_HEIGHT = 7.f;
constexpr float FLOOR_DEPTH = 0.1f;


void renderFloor(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const ShaderManager& room, Floor floor);

void renderWall(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const ShaderManager& room, Wall wall);

void renderRoomOneBlinn(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const BlinnPhongManager& room, LightManager ligthManager, RoomTextureID textureId);

void renderRoomOneFlat(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const FlatPaintingManager& room);

void renderRoomTwoBlinn(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const BlinnPhongManager& room, LightManager ligthManager, RoomTextureID textureId);

void renderRoomTwoFlat(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const FlatPaintingManager& room);
