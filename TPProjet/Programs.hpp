#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glimac/glm.hpp>
#include <glimac/Program.hpp>
#include <glimac/FilePath.hpp>

using namespace glimac;

struct MuseumProgram {
    Program m_Program;

    GLint uMVPMatrix;
    GLint uMVMatrix;
    GLint uNormalMatrix;
    GLint uFloorTexture;
    GLint uWallTexture;

    MuseumProgram(const FilePath& applicationPath):
        m_Program(loadProgram(applicationPath.dirPath() + "TPProjet/shaders/3D.vs.glsl",
                              applicationPath.dirPath() + "TPProjet/shaders/multiTex3D.fs.glsl")) {
        uMVPMatrix = glGetUniformLocation(m_Program.getGLId(), "uMVPMatrix");
        uMVMatrix = glGetUniformLocation(m_Program.getGLId(), "uMVMatrix");
        uNormalMatrix = glGetUniformLocation(m_Program.getGLId(), "uNormalMatrix");
        uFloorTexture = glGetUniformLocation(m_Program.getGLId(), "uFloorTexture");
        uWallTexture = glGetUniformLocation(m_Program.getGLId(), "uWallTexture");
    }
};

struct SkyboxProgram {
    Program m_Program;

    GLint uMVPMatrix;
    GLint uMVMatrix;
    GLint uSkyboxTexture;

    SkyboxProgram(const FilePath& applicationPath):
        m_Program(loadProgram(applicationPath.dirPath() + "TPProjet/shaders/test.vs.glsl",
                              applicationPath.dirPath() + "TPProjet/shaders/test.fs.glsl")) {
        uMVPMatrix = glGetUniformLocation(m_Program.getGLId(), "uMVPMatrix");
        uMVMatrix = glGetUniformLocation(m_Program.getGLId(), "uMVMatrix");
        uSkyboxTexture = glGetUniformLocation(m_Program.getGLId(), "uSkyboxTexture");
    }
};