#include "postprocessing.h"
#include "../shaderloader.h"
#include "../settings.h"

void PostProcessing::initialize(int width, int height, GLuint defaultFBO)
{
    m_fbo_width = width;
    m_fbo_height = height;

    m_passthrough_shader = ShaderLoader::createShaderProgram(":/resources/shaders/texture.vert", ":/resources/shaders/passthrough.frag");

    m_ascii.initialize();
    m_bloom.initialize(width, height);
    m_tonemap_shader = ShaderLoader::createShaderProgram(":/resources/shaders/texture.vert", ":/resources/shaders/tonemap.frag");
    m_dog_shader = ShaderLoader::createShaderProgram(":/resources/shaders/texture.vert", ":/resources/shaders/dog.frag");
    m_sobel_shader = ShaderLoader::createShaderProgram(":/resources/shaders/texture.vert", ":/resources/shaders/sobel.frag");

    m_effects.push_back({"Bloom", 0, false});
    m_effects.push_back({"Tone Mapping", m_tonemap_shader, false});
    m_effects.push_back({"ASCII", m_ascii.getShader(), false});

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

    // Unbind the FBO
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFBO);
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

    // Unbind the FBO
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFBO);
}

void PostProcessing::paintTexture(GLuint texture, GLuint shader){
    glUseProgram(shader);

    GLint texLoc = glGetUniformLocation(shader, "myTexture");
    glUniform1i(texLoc, 0);
    if (shader == m_tonemap_shader) {
        glUniform1f(glGetUniformLocation(shader, "exposure"), settings.exposure);
    }

    glBindVertexArray(m_fullscreen_vao);

    // Bind "texture" to slot 0
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    if(shader == m_ascii.getShader()) {
        m_ascii.bind(m_fbo_width, m_fbo_height);
    }

    glDrawArrays(GL_TRIANGLES, 0, 6);

    if(shader == m_ascii.getShader()) {
        m_ascii.unbind();
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);

    glBindVertexArray(0);
    glUseProgram(0);
}

GLuint PostProcessing::applyPingPong(GLuint texture){
    bool writeToB = texture != m_fbo_b_texture;

    for (int i = 0; i < m_effects.size(); i++){
        PostEffect effect = m_effects[i];
        if (!effect.enabled) continue;
        if (effect.name == "Bloom") {
            m_bloom.setThreshold(settings.bloomThreshold);
            m_bloom.setIntensity(settings.bloomIntensity);
            texture = m_bloom.apply(texture);
            continue;
        }

        // DoG edge mask, then Sobel edge direction, right before ASCII
        if (effect.name == "ASCII") {
            glDisable(GL_BLEND);
            for (GLuint edgeShader : {m_dog_shader, m_sobel_shader}) {
                if(writeToB){
                    glBindFramebuffer(GL_FRAMEBUFFER, m_fbo_b);
                    paintTexture(texture, edgeShader);
                    texture = m_fbo_b_texture;
                } else {
                    glBindFramebuffer(GL_FRAMEBUFFER, m_fbo_a);
                    paintTexture(texture, edgeShader);
                    texture = m_fbo_a_texture;
                }
                writeToB = !writeToB;
            }
        }

        if(writeToB){
            glBindFramebuffer(GL_FRAMEBUFFER, m_fbo_b);
            paintTexture(texture, effect.shader);
            texture = m_fbo_b_texture;
        } else {
            glBindFramebuffer(GL_FRAMEBUFFER, m_fbo_a);
            paintTexture(texture, effect.shader);
            texture = m_fbo_a_texture;
        }

        writeToB = !writeToB;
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

    m_bloom.resize(width, height);

    // Regenerate your FBOs
    makeFBOA(defaultFBO);
    makeFBOB(defaultFBO);
}

void PostProcessing::finish(){
    m_ascii.finish();
    m_bloom.finish();
    glDeleteProgram(m_tonemap_shader);
    glDeleteProgram(m_dog_shader);
    glDeleteProgram(m_sobel_shader);

    glDeleteProgram(m_passthrough_shader);
    glDeleteVertexArrays(1, &m_fullscreen_vao);
    glDeleteBuffers(1, &m_fullscreen_vbo);

    deleteFBOs();
    m_effects.clear();
}

GLuint PostProcessing::getFBO() const {
    return m_fbo_a;
}

GLuint PostProcessing::getTexture() const {
    return m_fbo_a_texture;
}

GLuint PostProcessing::getPassthroughShader() const {
    return m_passthrough_shader;
}