#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glimac/glm.hpp>
#include <glimac/FilePath.hpp>
#include <glimac/Program.hpp>
#include <glimac/Cuboid.hpp>
#include <glimac/Image.hpp>
#include <glm/gtc/random.hpp>
#include <vector>
#include <glimac/FreeflyCamera.hpp>
#include "loadCubeMap.hpp"
#include "loadTexture.hpp"
#include "Museum.hpp"

using namespace glimac;

int window_width  = 1366;
int window_height = 768;
FreeflyCamera camera(15, 30, 0, 270);

float last_xpos = 0;
float last_ypos = 0;
float speed = 0.3;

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
            case GLFW_KEY_Q : glfwDestroyWindow(window);
        }
    }
}

static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
}

static void scroll_callback(GLFWwindow* window, double /*xoffset*/, double /*yoffset*/)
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

int main(int argc, char** argv)
{
    /*
    if (argc < 3){
		std::cout << "Veuillez entrer le fichier Vertex Shader puis le Fragment Shader" << std::endl;
		return 1;
	}
    */

    /* Initialize the library */
    if (!glfwInit()) {
        return -1;
    }

    /* Create a window and its OpenGL context */
    GLFWwindow* window = glfwCreateWindow(window_width, window_height, "Funky Musuem", nullptr, nullptr);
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
    MuseumProgram museumProgram(applicationPath);
    
    /* Texture loading / binding */
    FilePath floorPath("../assets/overlook_hotel.jpg");
    auto floorTexture = loadTexture(floorPath, true);

    FilePath wallPath("../assets/wall.png");
    auto wallTexture = loadTexture(wallPath, true);

    /*Shapes*/
    Cuboid cuboid(1, 1, 1);


    glEnable(GL_DEPTH_TEST);

    glm::mat4 musemProjMatrix = glm::perspective(glm::radians(70.f), (window_width*1.f/window_height*1.f), 0.1f, 100.f);
    glm::mat4 musemMVMatrix;
    glm::mat4 musemNormalMatrix;
    
    GLuint vbo;
	const GLuint VERTEX_ATTR_POSITION = 0;
	const GLuint VERTEX_ATTR_NORMAL = 1;
    const GLuint VERTEX_ATTR_TEX = 2;
	glGenBuffers(1,&vbo);
	glBindBuffer(GL_ARRAY_BUFFER,vbo);
	glBufferData(GL_ARRAY_BUFFER, cuboid.getVertexCount() * sizeof(ShapeVertex), cuboid.getDataPointer(), GL_STATIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER,0);

	GLuint vao;
	glGenVertexArrays(1,&vao);
	glBindVertexArray(vao);
	glBindBuffer(GL_ARRAY_BUFFER,vbo);
	glEnableVertexAttribArray(VERTEX_ATTR_POSITION);
	glVertexAttribPointer(VERTEX_ATTR_POSITION, 3, GL_FLOAT, GL_FALSE, sizeof(ShapeVertex), (const GLvoid*)offsetof(ShapeVertex, position));

	glEnableVertexAttribArray(VERTEX_ATTR_NORMAL);
	glVertexAttribPointer(VERTEX_ATTR_NORMAL, 3, GL_FLOAT, GL_FALSE, sizeof(ShapeVertex), (const GLvoid*)offsetof(ShapeVertex, normal));

    glEnableVertexAttribArray(VERTEX_ATTR_TEX);
	glVertexAttribPointer(VERTEX_ATTR_TEX, 2, GL_FLOAT, GL_FALSE, sizeof(ShapeVertex), (const GLvoid*)offsetof(ShapeVertex, texCoords));

	glBindBuffer(GL_ARRAY_BUFFER,0);
	glBindVertexArray(vao);

    
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.5f, 0.5f, 1.f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        /*********************************
        * RENDERING CODE
        *********************************/
        auto camView = camera.getViewMatrix();

        glBindVertexArray(vao);

        museumProgram.m_Program.use();
        glUniform1i(museumProgram.uFloorTexture, 0);
        glUniform1i(museumProgram.uWallTexture, 1);
        auto floor_depth = 0.1;
        auto wall_height = 10;

        /*Floor*/
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, floorTexture);
        musemMVMatrix = camView;
        renderFloor(musemMVMatrix, musemProjMatrix, musemNormalMatrix, museumProgram, floor_depth);
        glBindTexture(GL_TEXTURE_2D, 0);

        /*Walls*/
        glBindTexture(GL_TEXTURE_2D, wallTexture);
        musemMVMatrix = camView;
        renderWalls(musemMVMatrix, musemProjMatrix, musemNormalMatrix, museumProgram, wall_height);
        glBindTexture(GL_TEXTURE_2D, 0);

        


        glBindVertexArray(0);

        /* Swap front and back buffers */
        glfwSwapBuffers(window);
        /* Poll for and process events */
        glfwPollEvents();
    }
    
    glDeleteBuffers(1,&vbo);
	glDeleteVertexArrays(1,&vao);
    glDeleteTextures(1, &floorTexture);
    glDeleteTextures(1, &wallTexture);

    glfwTerminate();
    return 0;
}