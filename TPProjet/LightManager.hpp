#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glimac/glm.hpp>
#include <vector>

struct Light {
    glm::vec3 position;
    glm::vec3 intensity;
};

class LightManager{
    public : 
        void addPointLight(glm::vec3 pos, glm::vec3 intensity){
            pointLights.push_back(Light{pos, intensity});
        }

        void addDirectionalLight(glm::vec3 pos, glm::vec3 intensity){
            directionaLights.push_back(Light{pos, intensity});
        }

        const std::vector<Light>& getPointLights() const {
            return pointLights;
        }

        const std::vector<Light>& getDirectionalLights() const {
            return directionaLights;
        }

    private :
        std::vector<Light> pointLights = {};
        std::vector<Light> directionaLights = {};
};