#include "Museum.hpp"


void renderFloor(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const ShaderManager& room, Floor floor){
    auto viewMatrix = MVMatrix;
    auto projMatrix = ProjMatrix;
    auto normalMatrix = NormalMatrix;
    viewMatrix = glm::translate(viewMatrix, floor.position);
    viewMatrix = glm::scale(viewMatrix, floor.scale);
    normalMatrix = glm::transpose(glm::inverse(viewMatrix));
    glUniformMatrix4fv(room.uMVPMatrix, 1, GL_FALSE, glm::value_ptr(projMatrix * viewMatrix));
    glUniformMatrix4fv(room.uMVMatrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(room.uNormalMatrix, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void renderWall(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const ShaderManager& room, Wall wall){

    auto viewMatrix = MVMatrix;
    auto projMatrix = ProjMatrix;
    auto normalMatrix = NormalMatrix;

    viewMatrix = glm::translate(viewMatrix, wall.position);
    viewMatrix = glm::scale(viewMatrix, wall.scale);
    normalMatrix = glm::transpose(glm::inverse(viewMatrix));
    glUniformMatrix4fv(room.uMVPMatrix, 1, GL_FALSE, glm::value_ptr(projMatrix * viewMatrix));
    glUniformMatrix4fv(room.uMVMatrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(room.uNormalMatrix, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void renderRoomOneBlinn(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const BlinnPhongManager& room, LightManager lightManager, RoomTextureID textureId) {
    std::vector<Wall> walls = {
        Wall{glm::vec3(-11,  WALL_HEIGHT/2, 12.25), glm::vec3(20, WALL_HEIGHT, 0.5)},
        Wall{glm::vec3(-11,  WALL_HEIGHT/2, -12.25), glm::vec3(20, WALL_HEIGHT, 0.5)},
        Wall{glm::vec3(-21.25,  WALL_HEIGHT/2, 0), glm::vec3(0.5, WALL_HEIGHT, 24)},
        Wall{glm::vec3(-0.75,  WALL_HEIGHT/2, -7), glm::vec3(0.5, WALL_HEIGHT, 10)},
        Wall{glm::vec3(-0.75,  WALL_HEIGHT/2, 7), glm::vec3(0.5, WALL_HEIGHT, 10)},
        Wall{glm::vec3(0,  WALL_HEIGHT/2, -2.25), glm::vec3(2, WALL_HEIGHT, 0.5)},
        Wall{glm::vec3(0,  WALL_HEIGHT/2, 2.25), glm::vec3(2, WALL_HEIGHT, 0.5)},
    };

    std::vector<Floor> floors = {
        Floor{glm::vec3(0, 0, 0), glm::vec3(2, FLOOR_DEPTH, 4)},
        Floor{glm::vec3(-11, 0, 0), glm::vec3(20, FLOOR_DEPTH, 24)}
    };
    auto viewMatrix = MVMatrix;

    auto& pointLights = lightManager.getPointLights();
    auto& dirLights   = lightManager.getDirectionalLights();
    auto numPoint = pointLights.size();
    auto numDir = dirLights.size();

    glUniform1i(room.uTexture, 0);
    glUniform1i(room.uNbLightPoint, numPoint);
    glUniform1i(room.uNbLightDir, numDir);


    for (int i = 0; i < numPoint; ++i) {
        glm::vec3 lightPos = glm::vec3(MVMatrix * glm::vec4(pointLights[i].position, 1.0f));

        glUniform3fv(room.uLightPoint[i].position, 1, glm::value_ptr(lightPos));
        glUniform3fv(room.uLightPoint[i].intensity, 1, glm::value_ptr(pointLights[i].intensity));
    }

    for (int i = 0; i < numDir; ++i) {
        glm::vec3 lightDir = glm::vec3(MVMatrix * glm::vec4(dirLights[i].position, 0.0f));

        glUniform3fv(room.uLightDir[i].position, 1, glm::value_ptr(lightDir));
        glUniform3fv(room.uLightDir[i].intensity, 1, glm::value_ptr(dirLights[i].intensity));
    }


    /*Floors*/
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureId.ground);
    glUniform3f(room.uKd, 0.65f, 0.60f, 0.55f);
    glUniform3f(room.uKs, 0.02f, 0.02f, 0.02f);
    glUniform1f(room.uShininess, 4.0f);
    
    for (auto& floor : floors){
        renderFloor(viewMatrix, ProjMatrix, NormalMatrix, room, floor);
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    

    /*Walls*/
    glBindTexture(GL_TEXTURE_2D, textureId.wall);
    glUniform3f(room.uKd, 0.72f, 0.70f, 0.66f);
    glUniform3f(room.uKs, 0.03f, 0.03f, 0.03f);
    glUniform1f(room.uShininess, 6.0f);

    viewMatrix = MVMatrix;
    for (auto& wall : walls){
        renderWall(viewMatrix, ProjMatrix, NormalMatrix, room, wall);
    }

    glBindTexture(GL_TEXTURE_2D, 0);
}


void renderRoomOneFlat(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const FlatPaintingManager& room) {
    std::vector<Wall> walls = {
        Wall{glm::vec3(-11,  WALL_HEIGHT/2, 12.25), glm::vec3(20, WALL_HEIGHT, 0.5)},
        Wall{glm::vec3(-11,  WALL_HEIGHT/2, -12.25), glm::vec3(20, WALL_HEIGHT, 0.5)},
        Wall{glm::vec3(-21.25,  WALL_HEIGHT/2, 0), glm::vec3(0.5, WALL_HEIGHT, 24)},
        Wall{glm::vec3(-0.75,  WALL_HEIGHT/2, -7), glm::vec3(0.5, WALL_HEIGHT, 10)},
        Wall{glm::vec3(-0.75,  WALL_HEIGHT/2, 7), glm::vec3(0.5, WALL_HEIGHT, 10)},
        Wall{glm::vec3(0,  WALL_HEIGHT/2, -2.25), glm::vec3(2, WALL_HEIGHT, 0.5)},
        Wall{glm::vec3(0,  WALL_HEIGHT/2, 2.25), glm::vec3(2, WALL_HEIGHT, 0.5)},
    };

    std::vector<Floor> floors = {
        Floor{glm::vec3(0, 0, 0), glm::vec3(2, FLOOR_DEPTH, 4)},
        Floor{glm::vec3(-11, 0, 0), glm::vec3(20, FLOOR_DEPTH, 24)}
    };
    auto viewMatrix = MVMatrix;

    //Floors
    glUniform3f(room.uBaseColor, 0.f, 1.0f, 1.0f);
    glUniform1f(room.uAlpha, 1.0f);
    for (auto& floor : floors){
        renderFloor(viewMatrix, ProjMatrix, NormalMatrix, room, floor);
    }

    //Walls
    viewMatrix = MVMatrix;
    for (auto& wall : walls){
        renderWall(viewMatrix, ProjMatrix, NormalMatrix, room, wall);
    }
}


void renderRoomTwoBlinn(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const BlinnPhongManager& room, LightManager lightManager, RoomTextureID textureId){
    
    std::vector<Wall> walls = {
        Wall{glm::vec3(11,  WALL_HEIGHT/2, 12.25), glm::vec3(20, WALL_HEIGHT, 0.5)},
        Wall{glm::vec3(11,  WALL_HEIGHT/2, -12.25), glm::vec3(20, WALL_HEIGHT, 0.5)},
        Wall{glm::vec3(21.25,  WALL_HEIGHT/2, 0), glm::vec3(0.5, WALL_HEIGHT, 24)},

        Wall{glm::vec3(0.75,  WALL_HEIGHT/2, 7), glm::vec3(0.5, WALL_HEIGHT, 10)},
        Wall{glm::vec3(0.75,  WALL_HEIGHT/2, -7), glm::vec3(0.5, WALL_HEIGHT, 10)}
    };
    auto floor = Floor{glm::vec3(11,  0, 0), glm::vec3(20, FLOOR_DEPTH, 24)};
    auto viewMatrix = MVMatrix;

    auto& pointLights = lightManager.getPointLights();
    auto& dirLights   = lightManager.getDirectionalLights();
    auto numPoint = pointLights.size();
    auto numDir = dirLights.size();

    glUniform1i(room.uTexture, 0);
    glUniform1i(room.uNbLightPoint, numPoint);
    glUniform1i(room.uNbLightDir, numDir);


    for (int i = 0; i < numPoint; ++i) {
        glm::vec3 lightPos = glm::vec3(viewMatrix * glm::vec4(pointLights[i].position, 1.0f));

        glUniform3fv(room.uLightPoint[i].position, 1, glm::value_ptr(lightPos));
        glUniform3fv(room.uLightPoint[i].intensity, 1, glm::value_ptr(pointLights[i].intensity));
    }

    for (int i = 0; i < numDir; ++i) {
        glm::vec3 lightDir = glm::vec3(viewMatrix * glm::vec4(dirLights[i].position, 0.0f));

        glUniform3fv(room.uLightDir[i].position, 1, glm::value_ptr(lightDir));
        glUniform3fv(room.uLightDir[i].intensity, 1, glm::value_ptr(dirLights[i].intensity));
    }


    /*Floors*/
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureId.ground);
    glUniform3f(room.uKd, 0.65f, 0.60f, 0.55f);
    glUniform3f(room.uKs, 0.02f, 0.02f, 0.02f);
    glUniform1f(room.uShininess, 4.0f);
    
    renderFloor(viewMatrix, ProjMatrix, NormalMatrix, room, floor);
    glBindTexture(GL_TEXTURE_2D, 0);
    

    /*Walls*/
    glBindTexture(GL_TEXTURE_2D, textureId.wall);
    glUniform3f(room.uKd, 0.72f, 0.70f, 0.66f);
    glUniform3f(room.uKs, 0.03f, 0.03f, 0.03f);
    glUniform1f(room.uShininess, 6.0f);

    viewMatrix = MVMatrix;
    for (auto& wall : walls){
        renderWall(viewMatrix, ProjMatrix, NormalMatrix, room, wall);
    }
    

    glBindTexture(GL_TEXTURE_2D, 0);
}


void renderRoomTwoFlat(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const glm::mat4& NormalMatrix, const FlatPaintingManager& room) {
    std::vector<Wall> walls = {
        Wall{glm::vec3(11,  WALL_HEIGHT/2, 12.25), glm::vec3(20, WALL_HEIGHT, 0.5)},
        Wall{glm::vec3(11,  WALL_HEIGHT/2, -12.25), glm::vec3(20, WALL_HEIGHT, 0.5)},
        Wall{glm::vec3(21.25,  WALL_HEIGHT/2, 0), glm::vec3(0.5, WALL_HEIGHT, 24)},

        Wall{glm::vec3(0.75,  WALL_HEIGHT/2, 7), glm::vec3(0.5, WALL_HEIGHT, 10)},
        Wall{glm::vec3(0.75,  WALL_HEIGHT/2, -7), glm::vec3(0.5, WALL_HEIGHT, 10)}
    };
    auto floor = Floor{glm::vec3(11,  0, 0), glm::vec3(20, FLOOR_DEPTH, 24)};
    auto viewMatrix = MVMatrix;


    //Floors
    glUniform3f(room.uBaseColor, 0.f, 1.0f, 1.0f);
    glUniform1f(room.uAlpha, 1.0f);
    renderFloor(viewMatrix, ProjMatrix, NormalMatrix, room, floor);

    //Walls
    viewMatrix = MVMatrix;
    for (auto& wall : walls){
        renderWall(viewMatrix, ProjMatrix, NormalMatrix, room, wall);
    }
}
