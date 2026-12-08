#ifndef GLMESH_H
#define GLMESH_H

#include <GL/glew.h>
#include <vector>

class GLMesh
{
public:
    GLMesh();
    void upload(const std::vector<float>& vertexData);
    void draw();
    void cleanup();

private:
    GLuint m_vbo = 0;    // Stores id of VBO
    GLuint m_vao = 0;    // Stores id of VAO
    GLsizei m_vertexCount = 0;
};

#endif // GLMESH_H