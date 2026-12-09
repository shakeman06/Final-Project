#include "ascii.h"
#include "../shaderloader.h"
#include "../settings.h"

#include <QImage>
#include <QString>

void ASCII::initialize(){
    m_ascii_shader = ShaderLoader::createShaderProgram(":/resources/shaders/texture.vert", ":/resources/shaders/ascii.frag");

    // Prepare filepath
    QString atlas_filepath = QString(":/resources/images/ascii_atlas.png");
    QString edge_fileapth = QString(":/resources/images/edge_atlas.png");

    // Obtain image from filepath
    QImage atlas_image = QImage(atlas_filepath);
    QImage edge_image = QImage(edge_fileapth);

    // Set cell size for upsampling
    m_cellSize = 8.f;

    // Format image to fit OpenGL
    atlas_image = atlas_image.convertToFormat(QImage::Format_RGBA8888).mirrored();

    glGenTextures(1, &m_ascii_atlas);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_ascii_atlas);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, atlas_image.width(), atlas_image.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, atlas_image.bits());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);

    glUseProgram(m_ascii_shader);
    GLint asciiLoc = glGetUniformLocation(m_ascii_shader, "asciiAtlas");
    glUniform1i(asciiLoc, 1);
    glUseProgram(0);

    edge_image = edge_image.convertToFormat(QImage::Format_RGBA8888).mirrored();

    glGenTextures(1, &m_edge_atlas);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_edge_atlas);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, edge_image.width(), edge_image.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, edge_image.bits());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);

    glUseProgram(m_ascii_shader);
    GLint edgeLoc = glGetUniformLocation(m_ascii_shader, "edgeAtlas");
    glUniform1i(edgeLoc, 2);
    glUseProgram(0);
}

void ASCII::bind(int width, int height){
    GLint ssLoc = glGetUniformLocation(m_ascii_shader, "screenSize");
    glUniform2f(ssLoc, width, height);

    m_cellSize = settings.asciiCellSize;
    GLint csLoc = glGetUniformLocation(m_ascii_shader, "cellSize");
    glUniform2f(csLoc, m_cellSize, m_cellSize);
    glUniform1i(glGetUniformLocation(m_ascii_shader, "monochrome"), !settings.asciiColor);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_ascii_atlas);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, m_edge_atlas);

    glActiveTexture(GL_TEXTURE0);
}

void ASCII::unbind(){
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);
}

void ASCII::finish(){
    glDeleteProgram(m_ascii_shader);
    glDeleteTextures(1, &m_ascii_atlas);
    glDeleteTextures(1, &m_edge_atlas);

}

GLuint ASCII::getShader() const {
    return m_ascii_shader;
}