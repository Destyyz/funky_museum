#include "Skybox.hpp"

void renderSkybox(const glm::mat4& MVMatrix, const glm::mat4& ProjMatrix, const Skybox& skybox, GLuint skyboxTexture) {
    skybox.m_Program.use();
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTexture);
    glUniform1i(skybox.uSkyboxTexture, 0);

    glUniformMatrix4fv(skybox.uMVPMatrix, 1, GL_FALSE, glm::value_ptr(ProjMatrix));
    glUniformMatrix4fv(skybox.uMVMatrix, 1, GL_FALSE, glm::value_ptr(MVMatrix));

    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
    glBindVertexArray(0);
}