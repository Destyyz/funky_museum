#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glimac/glm.hpp>
#include <glimac/Program.hpp>
#include <glimac/FilePath.hpp>
#include <glimac/common.hpp>
#include <string>
#include <vector>
#include <iostream>

#define MAX_LIGHTS 16

using namespace glimac;

struct LightUniform
{
    GLint position;
    GLint intensity;
};

struct RoomTextureID{
    GLuint ground;
    GLuint wall;
};

class ShaderManager {
public:
    GLint uMVPMatrix = -1;
    GLint uMVMatrix = -1;
    GLint uNormalMatrix = -1;

protected:
    void initCommonUniforms(GLuint program) {
        uMVPMatrix = glGetUniformLocation(program, "uMVPMatrix");
        uMVMatrix = glGetUniformLocation(program, "uMVMatrix");
        uNormalMatrix = glGetUniformLocation(program, "uNormalMatrix");
    }
};

class BlinnPhongManager : public ShaderManager {
    public : 
        Program m_Program;
        GLint uTexture;

        std::vector<LightUniform> uLightPoint;
        std::vector<LightUniform> uLightDir;
        GLint uNbLightPoint;
        GLint uNbLightDir;

        GLint uKd;
        GLint uKs;
        GLint uShininess;
        

        BlinnPhongManager(const FilePath& applicationPath)
        : m_Program(loadProgram(applicationPath.dirPath() + "TPProjet/shaders/3D.vs.glsl",
                                applicationPath.dirPath() + "TPProjet/shaders/lightsTextures.fs.glsl")) {
            GLuint program = m_Program.getGLId();
            initCommonUniforms(program);
            uTexture = glGetUniformLocation(program, "uTexture");
            
            uLightPoint.resize(MAX_LIGHTS);
            uLightDir.resize(MAX_LIGHTS);

            for (auto i = 0; i < MAX_LIGHTS; ++i)
            {
                auto pointPrefix = "uLightPoint[" + std::to_string(i) + "]";
                uLightPoint[i].position = glGetUniformLocation(program, (pointPrefix + ".position").c_str());
                uLightPoint[i].intensity = glGetUniformLocation(program, (pointPrefix + ".intensity").c_str());

                auto dirPrefix = "uLightDir[" + std::to_string(i) + "]";
                uLightDir[i].position = glGetUniformLocation(program, (dirPrefix + ".position").c_str());
                uLightDir[i].intensity = glGetUniformLocation(program, (dirPrefix + ".intensity").c_str());
            }
            uNbLightPoint = glGetUniformLocation(program, "uNbLightPoint");
            uNbLightDir = glGetUniformLocation(program, "uNbLightDir");
            

            uKd = glGetUniformLocation(program, "uKd");
            uKs = glGetUniformLocation(program, "uKs");
            uShininess = glGetUniformLocation(program, "uShininess");
        }
};


class FlatPaintingManager : public ShaderManager{
    public : 
        Program m_Program;

        GLint uBaseColor;
        GLint uAlpha;

        FlatPaintingManager(const FilePath& applicationPath)
        : m_Program(loadProgram(applicationPath.dirPath() + "TPProjet/shaders/3D.vs.glsl",
                                applicationPath.dirPath() + "TPProjet/shaders/flatPainting.fs.glsl")) {
            GLuint program = m_Program.getGLId();
            initCommonUniforms(program);
            uBaseColor = glGetUniformLocation(program, "uBaseColor");
            uAlpha = glGetUniformLocation(program, "uAlpha");
    }
};

struct Skybox {
    Program m_Program;

    GLint uMVPMatrix;
    GLint uMVMatrix;
    GLint uSkyboxTexture;

    Skybox(const FilePath& applicationPath):
        m_Program(loadProgram(applicationPath.dirPath() + "TPProjet/shaders/skybox.vs.glsl",
                              applicationPath.dirPath() + "TPProjet/shaders/skybox.fs.glsl")) {
        uMVPMatrix = glGetUniformLocation(m_Program.getGLId(), "uMVPMatrix");
        uMVMatrix = glGetUniformLocation(m_Program.getGLId(), "uMVMatrix");
        uSkyboxTexture = glGetUniformLocation(m_Program.getGLId(), "uSkyboxTexture");
    }
};