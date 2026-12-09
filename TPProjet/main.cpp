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

using namespace glimac;

int window_width  = 800;
int window_height = 800;
int nb_moons = 10;
FreeflyCamera camera;

float last_xpos = 0;
float last_ypos = 0;

static void key_callback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/)
{

    if (action == GLFW_PRESS || action == GLFW_REPEAT)
    {
        switch(key){
            case GLFW_KEY_A : 
                camera.moveLeft(1); break;
            case GLFW_KEY_D : 
                camera.moveLeft(-1); break;
            case GLFW_KEY_W : 
                camera.moveFront(1); break;
            case GLFW_KEY_S : 
                camera.moveFront(-1); break;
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
    if (argc < 3){
		std::cout << "Veuillez entrer le fichier Vertex Shader puis le Fragment Shader" << std::endl;
		return 1;
	}

    /* Initialize the library */
    if (!glfwInit()) {
        return -1;
    }

    /* Create a window and its OpenGL context */
    GLFWwindow* window = glfwCreateWindow(window_width, window_height, "TP1", nullptr, nullptr);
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
	Program program = loadProgram(applicationPath.dirPath() + "TPProjet/shaders/" + argv[1],
									applicationPath.dirPath() + "TPProjet/shaders/" + argv[2]);
	program.use();

    
    /* Texture loading / binding */
    std::unique_ptr<Image> floor_ptr = loadImage("../assets/back.jpg");
	if (floor_ptr == NULL){
		std::cout << "Image mal chargée ou non trouvée" << std::endl;
		return 1;
	}

	GLuint floorTexture;
	glGenTextures(1, &floorTexture);
	glBindTexture(GL_TEXTURE_2D, floorTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, floor_ptr->getWidth(), floor_ptr->getHeight(), 0, GL_RGBA, GL_FLOAT, floor_ptr->getPixels());
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); //linear filter
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); //linear filter
	glBindTexture(GL_TEXTURE_2D, 0);


    /*Shapes*/
    Cuboid cuboid(1, 1, 1);


    /*Uniform*/
    GLint id_uMVPMatrix = glGetUniformLocation(program.getGLId(), "uMVPMatrix");
	GLint id_uMVMatrix = glGetUniformLocation(program.getGLId(), "uMVMatrix");
	GLint id_uNormalMatrix = glGetUniformLocation(program.getGLId(), "uNormalMatrix");
    GLint id_uFloortexture = glGetUniformLocation(program.getGLId(), "uFloortexture");
    glEnable(GL_DEPTH_TEST);

    glm::mat4 ProjMatrix = glm::perspective(glm::radians(70.f), (window_width*1.f/window_height*1.f), 0.1f, 100.f);
    glm::mat4 MVMatrix;
    glm::mat4 NormalMatrix;
    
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


        /*Floor*/
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, floorTexture);
        glUniform1i(id_uFloortexture, 0);

        MVMatrix = camView;
        MVMatrix = glm::scale(MVMatrix, glm::vec3(24, 0.5, 20));
        NormalMatrix = glm::transpose(glm::inverse(MVMatrix));
        glUniformMatrix4fv(id_uMVPMatrix, 1, GL_FALSE, glm::value_ptr(ProjMatrix * MVMatrix));
        glUniformMatrix4fv(id_uMVMatrix, 1, GL_FALSE, glm::value_ptr(MVMatrix));
        glUniformMatrix4fv(id_uNormalMatrix, 1, GL_FALSE, glm::value_ptr(NormalMatrix));

        glDrawArrays(GL_TRIANGLES, 0, cuboid.getVertexCount());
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

    glfwTerminate();
    return 0;
}