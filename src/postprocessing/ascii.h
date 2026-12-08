#pragma once

#include "GL/glew.h"

class ASCII
{
public:
    void initialize();
    void resize(int width, int height);
    void setCellSize(int size);
    void setColor(bool color);
    void bind() const;
    void unbind() const;
    void finish();

    GLuint getShader() const;

private:
    GLuint m_ascii_atlas;
    GLuint m_ascii_shader;
    int m_width = 1;
    int m_height = 1;
    int m_cellSize = 8;
    bool m_color = true;
};