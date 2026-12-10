#include "Museum.hpp"

void renderFloor(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const MuseumProgram& museumProgram, float floor_depth){
    auto viewMatrix = MVMatrix;
    auto projMatrix = ProjMatrix;
    auto normalMatrix = NormalMatrix;
    viewMatrix = glm::scale(viewMatrix, glm::vec3(2, floor_depth, 4));
    normalMatrix = glm::transpose(glm::inverse(viewMatrix));
    glUniformMatrix4fv(museumProgram.uMVPMatrix, 1, GL_FALSE, glm::value_ptr(projMatrix * viewMatrix));
    glUniformMatrix4fv(museumProgram.uMVMatrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(museumProgram.uNormalMatrix, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    glDrawArrays(GL_TRIANGLES, 0, 36);

    viewMatrix = MVMatrix;
    viewMatrix = glm::translate(viewMatrix, glm::vec3(-11, 0, 0));
    viewMatrix = glm::scale(viewMatrix, glm::vec3(20, floor_depth, 24));
    glUniformMatrix4fv(museumProgram.uMVPMatrix, 1, GL_FALSE, glm::value_ptr(projMatrix * viewMatrix));
    glUniformMatrix4fv(museumProgram.uMVMatrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(museumProgram.uNormalMatrix, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    glDrawArrays(GL_TRIANGLES, 0, 36);

    viewMatrix = MVMatrix;
    viewMatrix = glm::translate(viewMatrix, glm::vec3(11, 0, 0));
    viewMatrix = glm::scale(viewMatrix, glm::vec3(20, floor_depth, 24));
    glUniformMatrix4fv(museumProgram.uMVPMatrix, 1, GL_FALSE, glm::value_ptr(projMatrix * viewMatrix));
    glUniformMatrix4fv(museumProgram.uMVMatrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(museumProgram.uNormalMatrix, 1, GL_FALSE, glm::value_ptr(normalMatrix));

    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void renderWall(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const MuseumProgram& museumProgram, glm::vec3 offset, glm::vec3 scale){

    auto viewMatrix = MVMatrix;
    auto projMatrix = ProjMatrix;
    auto normalMatrix = NormalMatrix;

    viewMatrix = glm::translate(viewMatrix, offset);
    viewMatrix = glm::scale(viewMatrix, scale);
    normalMatrix = glm::transpose(glm::inverse(viewMatrix));
    glUniformMatrix4fv(museumProgram.uMVPMatrix, 1, GL_FALSE, glm::value_ptr(projMatrix * viewMatrix));
    glUniformMatrix4fv(museumProgram.uMVMatrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(museumProgram.uNormalMatrix, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    glDrawArrays(GL_TRIANGLES, 0, 36);

}

void renderWalls(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const MuseumProgram& museumProgram, float wall_height){
    std::vector<glm::vec3> offsets = {glm::vec3(0,  wall_height/2, -2.25), 
        glm::vec3(0,  wall_height/2, 2.25), 
        glm::vec3(11,  wall_height/2, 12.25), 
        glm::vec3(11,  wall_height/2, -12.25),
        glm::vec3(-11,  wall_height/2, 12.25),
        glm::vec3(-11,  wall_height/2, -12.25), 
        glm::vec3(-21.25,  wall_height/2, 0),
        glm::vec3(21.25,  wall_height/2, 0),

        glm::vec3(0.75,  wall_height/2, 7),
        glm::vec3(0.75,  wall_height/2, -7),
        glm::vec3(-0.75,  wall_height/2, -7),
        glm::vec3(-0.75,  wall_height/2, 7)
    };

    std::vector<glm::vec3> scales = {glm::vec3(2, wall_height, 0.5), 
        glm::vec3(2, wall_height, 0.5), 
        glm::vec3(20, wall_height, 0.5),
        glm::vec3(20, wall_height, 0.5),
        glm::vec3(20, wall_height, 0.5),
        glm::vec3(20, wall_height, 0.5), 
        glm::vec3(0.5, wall_height, 24),
        glm::vec3(0.5, wall_height, 24),

        glm::vec3(0.5, wall_height, 10),
        glm::vec3(0.5, wall_height, 10),
        glm::vec3(0.5, wall_height, 10),
        glm::vec3(0.5, wall_height, 10)
    };
    
    for (auto i = 0; i < offsets.size(); i++){
        renderWall(MVMatrix, ProjMatrix, NormalMatrix, museumProgram, offsets[i], scales[i]);
    }
}