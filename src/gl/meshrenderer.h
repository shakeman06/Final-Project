#ifndef MESHRENDERER_H
#define MESHRENDERER_H

#include <GL/glew.h>
#include <vector>

class MeshRenderer
{
public:
    void initialize();
    void upload(const std::vector<float> &data);
    void paint() const;
    void finish();

private:
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLsizei m_vertexCount = 0;
};

#endif