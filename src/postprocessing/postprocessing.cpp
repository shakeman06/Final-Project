#include "postprocessing.h"
#include "../shaderloader.h"

#include <stdexcept>
#include <vector>

void PostProcessing::initialize(int width, int height, GLuint defaultFBO, const ASCII &ascii)
{
    m_fbo_width = width;
    m_fbo_height = height;

    m_passthrough_shader = ShaderLoader::createShaderProgram(":/resources/shaders/texture.vert", ":/resources/shaders/passthrough.frag");

    m_effects[ToneMapping].shader = ShaderLoader::createShaderProgram(
        ":/resources/shaders/texture.vert", ":/resources/shaders/tonemap.frag");
    m_effects[Ascii].shader = ascii.getShader();

    std::vector<GLfloat> fullscreen_quad_data =
        { //     POSITIONS    //     UVs    //
            -1.0f,  1.0f, 0.0f, 0.f, 1.f,
            -1.0f, -1.0f, 0.0f, 0.f, 0.f,
            1.0f, -1.0f, 0.0f, 1.f, 0.f,
            1.0f,  1.0f, 0.0f, 1.f, 1.f,
            -1.0f,  1.0f, 0.0f, 0.f, 1.f,
            1.0f, -1.0f, 0.0f, 1.f, 0.f
        };

    // Generate and bind a VBO and a VAO for a fullscreen quad
    glGenBuffers(1, &m_fullscreen_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_fullscreen_vbo);
    glBufferData(GL_ARRAY_BUFFER, fullscreen_quad_data.size()*sizeof(GLfloat), fullscreen_quad_data.data(), GL_STATIC_DRAW);
    glGenVertexArrays(1, &m_fullscreen_vao);
    glBindVertexArray(m_fullscreen_vao);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), reinterpret_cast<void*>(3*sizeof(GLfloat)));

    // Unbind the fullscreen quad's VBO and VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    makeFBOA(defaultFBO);
    makeFBOB(defaultFBO);
}

void PostProcessing::makeFBOA(GLuint defaultFBO){
    // Generate and bind an empty texture, set its min/mag filter interpolation, then unbind
    glGenTextures(1, &m_fbo_a_texture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_fbo_a_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_fbo_width, m_fbo_height, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    // Generate and bind a renderbuffer of the right size, set its format, then unbind
    glGenRenderbuffers(1, &m_fbo_a_renderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, m_fbo_a_renderbuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_fbo_width, m_fbo_height);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    // Generate and bind an FBO
    glGenFramebuffers(1, &m_fbo_a);
    glBindFramebuffer(GL_FRAMEBUFFER, m_fbo_a);

    // Add our texture as a color attachment, and our renderbuffer as a depth+stencil attachment, to our FBO
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_fbo_a_texture, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_fbo_a_renderbuffer);

    const bool complete = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFBO);
    if (!complete) throw std::runtime_error("Scene framebuffer is incomplete");
}

void PostProcessing::makeFBOB(GLuint defaultFBO){
    // Generate and bind an empty texture, set its min/mag filter interpolation, then unbind
    glGenTextures(1, &m_fbo_b_texture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_fbo_b_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_fbo_width, m_fbo_height, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    // Generate and bind an FBO
    glGenFramebuffers(1, &m_fbo_b);
    glBindFramebuffer(GL_FRAMEBUFFER, m_fbo_b);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_fbo_b_texture, 0);

    const bool complete = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFBO);
    if (!complete) throw std::runtime_error("Post-processing framebuffer is incomplete");
}

void PostProcessing::paintTexture(GLuint texture, GLuint shader, const ASCII *ascii) {
    glUseProgram(shader);

    const char *sampler = shader == m_passthrough_shader ? "tex" : "myTexture";
    glUniform1i(glGetUniformLocation(shader, sampler), 0);
    if (shader == m_effects[ToneMapping].shader) {
        glUniform1f(glGetUniformLocation(shader, "exposure"), m_exposure);
    }

    glBindVertexArray(m_fullscreen_vao);

    // Bind "texture" to slot 0
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    if (ascii) ascii->bind();

    glDrawArrays(GL_TRIANGLES, 0, 6);

    if (ascii) ascii->unbind();

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);

    glBindVertexArray(0);
    glUseProgram(0);
}

void PostProcessing::configure(bool toneMapping, float exposure, bool ascii) {
    m_effects[ToneMapping].enabled = toneMapping;
    m_effects[Ascii].enabled = ascii;
    m_exposure = exposure;
}

GLuint PostProcessing::applyPingPong(GLuint texture, const ASCII &ascii) {
    for (const PostEffect &effect : m_effects) {
        if (!effect.enabled) continue;

        const bool writeToB = texture != m_fbo_b_texture;
        glBindFramebuffer(GL_FRAMEBUFFER, writeToB ? m_fbo_b : m_fbo_a);
        paintTexture(texture, effect.shader, effect.shader == ascii.getShader() ? &ascii : nullptr);
        texture = writeToB ? m_fbo_b_texture : m_fbo_a_texture;
    }

    return texture;
}

void PostProcessing::deleteFBOs(){
    // Delete Texture, Renderbuffer, and Framebuffer memory
    glDeleteTextures(1, &m_fbo_a_texture);
    glDeleteTextures(1, &m_fbo_b_texture);
    glDeleteRenderbuffers(1, &m_fbo_a_renderbuffer);
    glDeleteFramebuffers(1, &m_fbo_a);
    glDeleteFramebuffers(1, &m_fbo_b);
}

void PostProcessing::resize(int width, int height, GLuint defaultFBO){
    deleteFBOs();

    m_fbo_width = width;
    m_fbo_height = height;

    // Regenerate your FBOs
    makeFBOA(defaultFBO);
    makeFBOB(defaultFBO);
}

void PostProcessing::finish(){
    glDeleteProgram(m_effects[ToneMapping].shader);
    glDeleteProgram(m_passthrough_shader);
    glDeleteVertexArrays(1, &m_fullscreen_vao);
    glDeleteBuffers(1, &m_fullscreen_vbo);

    deleteFBOs();
}

GLuint PostProcessing::getFBO() const {
    return m_fbo_a;
}

GLuint PostProcessing::getTexture() const {
    return m_fbo_a_texture;
}

void PostProcessing::present(GLuint texture) {
    paintTexture(texture, m_passthrough_shader);
}
