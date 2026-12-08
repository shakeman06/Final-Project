#pragma once

#include "GL/glew.h"
#include <array>
#include "ascii.h"

struct PostEffect {
    GLuint shader;
    bool enabled = false;
};

class PostProcessing
{
public:
    void initialize(int width, int height, GLuint defaultFBO, const ASCII &ascii);
    void resize(int width, int height, GLuint defaultFBO);
    void finish();

    void configure(bool toneMapping, float exposure, bool ascii);
    GLuint applyPingPong(GLuint texture, const ASCII &ascii);
    void present(GLuint texture);

    GLuint getFBO() const;
    GLuint getTexture() const;

private:
    void paintTexture(GLuint texture, GLuint shader, const ASCII *ascii = nullptr);
    enum Effect { ToneMapping, Ascii, EffectCount };
    std::array<PostEffect, EffectCount> m_effects{};
    float m_exposure = 0.5f;
    void makeFBOA(GLuint defaultFBO);
    void makeFBOB(GLuint defaultFBO);
    void deleteFBOs();

    int m_fbo_width;
    int m_fbo_height;

    GLuint m_fbo_a;
    GLuint m_fbo_a_texture;
    GLuint m_fbo_a_renderbuffer;

    GLuint m_fbo_b;
    GLuint m_fbo_b_texture;

    GLuint m_passthrough_shader;

    GLuint m_fullscreen_vbo;
    GLuint m_fullscreen_vao;
};