#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glimac/glm.hpp>
#include <glimac/FilePath.hpp>
#include <glimac/Program.hpp>
#include <glimac/Cuboid.hpp>
#include <glimac/Image.hpp>
#include <glimac/FPSCamera.hpp>
#include "loadTexture.hpp"
#include "Programs.hpp"
#include "Museum.hpp"
#include "Skybox.hpp"
#include <vector>

using namespace glimac;

FPSCamera camera(-15, 3, 0, 90);
float last_xpos = 0;
float last_ypos = 0;
float speed = 0.3;
bool linesMode = false;
int window_width  = 1366;
int window_height = 768;

static void key_callback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/)
{
    if (action == GLFW_PRESS || action == GLFW_REPEAT)
    {
        switch(key){
            case GLFW_KEY_A : 
                camera.moveLeft(speed); break;
            case GLFW_KEY_D : 
                camera.moveLeft(-speed); break;
            case GLFW_KEY_W : 
                camera.moveFront(speed); break;
            case GLFW_KEY_S : 
                camera.moveFront(-speed); break;
            case GLFW_KEY_Q : glfwDestroyWindow(window); break;
            case GLFW_KEY_L:
                glPolygonMode(GL_FRONT_AND_BACK, linesMode ? GL_LINE : GL_FILL);
                linesMode = !linesMode;
                break;
        }
    }
}

static void mouse_button_callback(GLFWwindow* /*window*/, int /*button*/, int /*action*/, int /*mods*/)
{
}

static void scroll_callback(GLFWwindow* /*window*/, double /*xoffset*/, double /*yoffset*/)
{
}

static void cursor_position_callback(GLFWwindow* /*window*/, double xpos, double ypos)
{
    camera.rotateLeft((last_xpos - xpos) / 200);
    camera.rotateUp((last_ypos - ypos) / 200);
    last_xpos = xpos;
    last_ypos = ypos;
}

static void size_callback(GLFWwindow* /*window*/, int width, int height)
{
    window_width  = width;
    window_height = height;
}

int main(int /*argc*/, char** argv)
{
    /* Initialize the library */
    if (!glfwInit()) {
        return -1;
    }

    /* Create a window and its OpenGL context */
    GLFWwindow* window = glfwCreateWindow(window_width, window_height, "Funky Museum", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    /* Intialize glad (loads the OpenGL functions) */
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        return -1;
    }

    /* Hook input callbacks */
    glfwSetKeyCallback(window, &key_callback);
    glfwSetMouseButtonCallback(window, &mouse_button_callback);
    glfwSetScrollCallback(window, &scroll_callback);
    glfwSetCursorPosCallback(window, &cursor_position_callback);
    glfwSetWindowSizeCallback(window, &size_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    /*********************************
    * INITIALIZATION CODE
    *********************************/
    FilePath applicationPath(argv[0]);

    BlinnPhongManager room(applicationPath);
    LightManager lightManagerOne;
    LightManager lightManagerTwo;
    
    FlatPaintingManager roomOneFlat(applicationPath);
    FlatPaintingManager roomTwoFlat(applicationPath);
    Skybox skybox(applicationPath);
    
    /* Texture loading*/
    auto floorTexture = loadTexture(FilePath("../assets/overlook_hotel.jpg"), true);
    auto wallTexture = loadTexture(FilePath("../assets/wall.png"), true);
    auto roomTexture = RoomTextureID{floorTexture, wallTexture};

    /*Shapes*/
    Cuboid cuboid(1, 1, 1);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glm::mat4 globalProjMatrix = glm::perspective(glm::radians(120.f), (window_width*1.f/window_height*1.f), 0.1f, 100.f);
    glm::mat4 globalNormalMatrix;
    
    GLuint roomVBO, roomVAO;
    const GLuint VERTEX_ATTR_POSITION = 0;
    const GLuint VERTEX_ATTR_NORMAL = 1;
    const GLuint VERTEX_ATTR_TEX = 2;
    glGenBuffers(1,&roomVBO);
    glBindBuffer(GL_ARRAY_BUFFER, roomVBO);
    glBufferData(GL_ARRAY_BUFFER, cuboid.getVertexCount() * sizeof(ShapeVertex), cuboid.getDataPointer(), GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glGenVertexArrays(1,&roomVAO);
    glBindVertexArray(roomVAO);
    glBindBuffer(GL_ARRAY_BUFFER, roomVBO);
    glEnableVertexAttribArray(VERTEX_ATTR_POSITION);
    glVertexAttribPointer(VERTEX_ATTR_POSITION, 3, GL_FLOAT, GL_FALSE, sizeof(ShapeVertex), (const GLvoid*)offsetof(ShapeVertex, position));
    glEnableVertexAttribArray(VERTEX_ATTR_NORMAL);
    glVertexAttribPointer(VERTEX_ATTR_NORMAL, 3, GL_FLOAT, GL_FALSE, sizeof(ShapeVertex), (const GLvoid*)offsetof(ShapeVertex, normal));
    glEnableVertexAttribArray(VERTEX_ATTR_TEX);
    glVertexAttribPointer(VERTEX_ATTR_TEX, 2, GL_FLOAT, GL_FALSE, sizeof(ShapeVertex), (const GLvoid*)offsetof(ShapeVertex, texCoords));
    glBindBuffer(GL_ARRAY_BUFFER, 0);


    /*Skybox initialization*/
    float skyboxVertices[] = {
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
        1.0f,  1.0f, -1.0f,
        1.0f,  1.0f,  1.0f,
        1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
        1.0f, -1.0f,  1.0f
    };

    GLuint skyboxVAO, skyboxVBO;
    glGenVertexArrays(1, &skyboxVAO);
    glGenBuffers(1, &skyboxVBO);
    glBindVertexArray(skyboxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    std::vector<FilePath> faces {
        FilePath("../assets/skybox/right.png"), 
        FilePath("../assets/skybox/left.png"), 
        FilePath("../assets/skybox/top.png"), 
        FilePath("../assets/skybox/bottom.png"), 
        FilePath("../assets/skybox/back.png"), 
        FilePath("../assets/skybox/front.png")
    };
    auto skyboxTexture = loadCubeMap(faces);

    /*Lights*/
    lightManagerOne.addPointLight(glm::vec3(-5.f, 3.f, 0.f), glm::vec3(50.0f, 0.f, 0.f));
    lightManagerOne.addDirectionalLight(glm::vec3(0.3f, 1.0f, 0.25f), glm::vec3(1.0f, 1.0f, 1.0f));

    lightManagerTwo.addPointLight(glm::vec3(10.f, 3.f, 0.f), glm::vec3(50.0f, 50.f, 50.f));
    

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window)) {
        glClearColor(1.f, 1.f, 1.f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        /*********************************
        * RENDERING CODE
        *********************************/
        
        auto posX = camera.getPosition().x;
        

        auto camView = camera.getViewMatrix();
        globalNormalMatrix = glm::transpose(glm::inverse(camView));

        glBindVertexArray(roomVAO);

        if (posX <= 0.f){
            room.m_Program.use();
            renderRoomOneBlinn(camView, globalProjMatrix, globalNormalMatrix, room, lightManagerOne, roomTexture);
            renderRoomTwoBlinn(camView, globalProjMatrix, globalNormalMatrix, room, lightManagerTwo, roomTexture);

        } else {
            roomOneFlat.m_Program.use();
            renderRoomOneFlat(camView, globalProjMatrix, globalNormalMatrix, roomOneFlat);

            roomTwoFlat.m_Program.use();
            renderRoomTwoFlat(camView, globalProjMatrix, globalNormalMatrix, roomTwoFlat);
        }
        glBindVertexArray(0);

        glBindVertexArray(skyboxVAO);
        glDepthFunc(GL_LEQUAL);
        renderSkybox(glm::mat4(glm::mat3(camView)), globalProjMatrix, skybox, skyboxTexture);
        glDepthFunc(GL_LESS);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    glDeleteBuffers(1, &roomVBO);
    glDeleteBuffers(1, &skyboxVBO);
    glDeleteVertexArrays(1, &roomVAO);
    glDeleteVertexArrays(1, &skyboxVAO);

    glDeleteTextures(1, &floorTexture);
    glDeleteTextures(1, &wallTexture);
    glDeleteTextures(1, &skyboxTexture);

    glfwTerminate();
    return 0;
}