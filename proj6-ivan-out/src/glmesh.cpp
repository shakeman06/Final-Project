#include "glmesh.h"
#include "realtime.h"

GLMesh::GLMesh() {}

void GLMesh::cleanup() {
    glDeleteBuffers(1, &m_vbo);
    glDeleteVertexArrays(1, &m_vao);

    m_vbo = 0;
    m_vao = 0;
}

void GLMesh::upload(const std::vector<float>& vertexData) {

    m_vertexCount = vertexData.size() / 6;

    if (m_vbo == 0) {
        glGenBuffers(1, &m_vbo);
    }

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * vertexData.size(), vertexData.data(), GL_STATIC_DRAW);

    if (m_vao == 0) {
        glGenVertexArrays(1, &m_vao);
    }

    glBindVertexArray(m_vao);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(GLfloat) * 6, reinterpret_cast<void*>(0));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GLfloat) * 6, reinterpret_cast<void*>(sizeof(GLfloat) * 3));

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void GLMesh::draw()
{

    glBindVertexArray(m_vao);

    glDrawArrays(GL_TRIANGLES, 0, m_vertexCount);

    glBindVertexArray(0);

}