#include "realtime.h"

#include <QCoreApplication>
#include <QMouseEvent>
#include <QKeyEvent>
#include <iostream>
#include "settings.h"
#include "shapes/Cube.h"
#include "shapes/Cone.h"
#include "shapes/Cylinder.h"
#include "shapes/Sphere.h"
#include "src/shaderloader.h"


// ================== Rendering the Scene!

Realtime::Realtime(QWidget *parent)
    : QOpenGLWidget(parent)
{
    m_prev_mouse_pos = glm::vec2(size().width()/2, size().height()/2);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);

    m_keyMap[Qt::Key_W]       = false;
    m_keyMap[Qt::Key_A]       = false;
    m_keyMap[Qt::Key_S]       = false;
    m_keyMap[Qt::Key_D]       = false;
    m_keyMap[Qt::Key_Control] = false;
    m_keyMap[Qt::Key_Space] = false;

    // If you must use this function, do not edit anything above this
}

void Realtime::finish() {
    killTimer(m_timer);
    this->makeCurrent();

    m_cubeMesh.cleanup();
    m_sphereMesh.cleanup();
    m_cylinderMesh.cleanup();
    m_coneMesh.cleanup();

    glDeleteProgram(m_shader);

    glDeleteProgram(m_texture_shader);

    glDeleteVertexArrays(1, &m_fullscreen_vao);
    glDeleteBuffers(1, &m_fullscreen_vbo);

    glDeleteTextures(1, &m_fbo_texture);
    glDeleteRenderbuffers(1, &m_fbo_renderbuffer);
    glDeleteFramebuffers(1, &m_fbo);

    this->doneCurrent();
}

void Realtime::initializeGL() {
    m_devicePixelRatio = this->devicePixelRatio();

    m_timer = startTimer(1000/60);
    m_elapsedTimer.start();

    // Initializing GL.
    // GLEW (GL Extension Wrangler) provides access to OpenGL functions.
    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        std::cerr << "Error while initializing GL: " << glewGetErrorString(err) << std::endl;
    }
    std::cout << "Initialized GL: Version " << glewGetString(GLEW_VERSION) << std::endl;

    // Allows OpenGL to draw objects appropriately on top of one another
    glEnable(GL_DEPTH_TEST);
    // Tells OpenGL to only draw the front face
    glEnable(GL_CULL_FACE);
    // Tells OpenGL how big the screen is
    glViewport(0, 0, size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio);

    // Students: anything requiring OpenGL calls when the program starts should be done here

    glViewport(0, 0, size().width(), size().height()); // Tells your computer the size of the screen it will draw to

    // Task 4: Set the clear color here
    glClearColor(0.f, 0.f, 0.f, 1.f);

    // Shader setup (DO NOT EDIT)
    m_shader = ShaderLoader::createShaderProgram(
        ":/resources/shaders/default.vert",
        ":/resources/shaders/default.frag"
        );

    m_texture_shader = ShaderLoader::createShaderProgram(
        ":/resources/shaders/texture.vert",
        ":/resources/shaders/texture.frag"
        );

    Cube cube;
    Sphere sphere;
    Cylinder cylinder;
    Cone cone;

    cube.updateParams(settings.shapeParameter1);
    sphere.updateParams(settings.shapeParameter1, settings.shapeParameter2);
    cylinder.updateParams(settings.shapeParameter1, settings.shapeParameter2);
    cone.updateParams(settings.shapeParameter1, settings.shapeParameter2);

    m_cubeMesh.upload(cube.generateShape());
    m_sphereMesh.upload(sphere.generateShape());
    m_cylinderMesh.upload(cylinder.generateShape());
    m_coneMesh.upload(cone.generateShape());

    std::vector<GLfloat> fullscreen_quad_data = {
        -1.f,  1.f, 0.f, 0.f, 1.f,
        -1.f, -1.f, 0.f, 0.f, 0.f,
        1.f, -1.f, 0.f, 1.f, 0.f,
        1.f,  1.f, 0.f, 1.f, 1.f,
        -1.f,  1.f, 0.f, 0.f, 1.f,
        1.f, -1.f, 0.f, 1.f, 0.f
    };

    glGenBuffers(1, &m_fullscreen_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_fullscreen_vbo);

    glBufferData(GL_ARRAY_BUFFER,
                 fullscreen_quad_data.size() * sizeof(GLfloat),
                 fullscreen_quad_data.data(),
                 GL_STATIC_DRAW);

    glGenVertexArrays(1, &m_fullscreen_vao);
    glBindVertexArray(m_fullscreen_vao);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                          5 * sizeof(GLfloat), 0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE,
                          5 * sizeof(GLfloat),
                          reinterpret_cast<void*>(3 * sizeof(GLfloat)));

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    m_fbo_width = width() * m_devicePixelRatio;
    m_fbo_height = height() * m_devicePixelRatio;

    makeFBO();
}

void Realtime::paintGL() {
    // Students: anything requiring OpenGL calls every frame should be done here

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (!m_cameraInitialized) {
        return;
    }

    // Remember the original output framebuffer
    GLint outputFBO;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &outputFBO);

    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);

    // PASS 1: Render scene into HDR framebuffer
    glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);

    glViewport(0, 0, m_fbo_width, m_fbo_height);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(m_shader);


    glm::mat4 view = m_camera.getViewMatrix();
    glm::mat4 proj = m_camera.getProjectionMatrix();

    GLint viewLoc = glGetUniformLocation(m_shader, "mv");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);

    GLint projLoc = glGetUniformLocation(m_shader, "mp");
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, &proj[0][0]);

    GLint kaLoc = glGetUniformLocation(m_shader, "m_ka");
    glUniform1f(kaLoc, m_renderData.globalData.ka);

    GLint kdLoc = glGetUniformLocation(m_shader, "m_kd");
    glUniform1f(kdLoc, m_renderData.globalData.kd);

    GLint ksLoc = glGetUniformLocation(m_shader, "m_ks");
    glUniform1f(ksLoc, m_renderData.globalData.ks);

    glm::vec3 cameraPos = glm::vec3(glm::inverse(m_camera.getViewMatrix())[3]);

    GLint cameraLoc = glGetUniformLocation(m_shader, "m_cameraPos");
    glUniform3f(cameraLoc, cameraPos.x, cameraPos.y, cameraPos.z);


    int numLights = std::min((int)m_renderData.lights.size(), 8);

    GLint numLoc = glGetUniformLocation(m_shader, "numLights");
    glUniform1i(numLoc, numLights);

    for (int i = 0; i < numLights; i++) {
        const SceneLightData &light = m_renderData.lights[i];

        std::string prefix = "lights[" + std::to_string(i) + "].";

        glUniform1i(glGetUniformLocation(m_shader, (prefix + "type").c_str()),
                    static_cast<int>(light.type));

        glUniform4f(glGetUniformLocation(m_shader, (prefix + "pos").c_str()),
                    light.pos.x, light.pos.y, light.pos.z, light.pos.w);

        glUniform4f(glGetUniformLocation(m_shader, (prefix + "dir").c_str()),
                    light.dir.x, light.dir.y, light.dir.z, light.dir.w);

        glUniform4f(glGetUniformLocation(m_shader, (prefix + "color").c_str()),
                    light.color.r, light.color.g, light.color.b, light.color.a);

        glUniform3f(glGetUniformLocation(m_shader, (prefix + "function").c_str()),
                    light.function.x, light.function.y, light.function.z);

        glUniform1f(glGetUniformLocation(m_shader, (prefix + "angle").c_str()),
                    light.angle);

        glUniform1f(glGetUniformLocation(m_shader, (prefix + "penumbra").c_str()),
                    light.penumbra);
    }

    GLint modelLoc = glGetUniformLocation(m_shader, "mm");

    GLint shininessLoc = glGetUniformLocation(m_shader, "m_shininess");

    GLint ambientMat = glGetUniformLocation(m_shader, "m_ambient");
    GLint diffuseMat = glGetUniformLocation(m_shader, "m_diffuse");
    GLint specularMat = glGetUniformLocation(m_shader, "m_specular");

    for (const RenderShapeData &shape : m_renderData.shapes) {
        glm::mat4 m_model = shape.ctm;

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, &m_model[0][0]);

        glUniform1f(shininessLoc, shape.primitive.material.shininess);

        glUniform4f(ambientMat,
                    shape.primitive.material.cAmbient.r,
                    shape.primitive.material.cAmbient.g,
                    shape.primitive.material.cAmbient.b,
                    shape.primitive.material.cAmbient.a);

        glUniform4f(diffuseMat,
                    shape.primitive.material.cDiffuse.r,
                    shape.primitive.material.cDiffuse.g,
                    shape.primitive.material.cDiffuse.b,
                    shape.primitive.material.cDiffuse.a);

        glUniform4f(specularMat,
                    shape.primitive.material.cSpecular.r,
                    shape.primitive.material.cSpecular.g,
                    shape.primitive.material.cSpecular.b,
                    shape.primitive.material.cSpecular.a);

        switch (shape.primitive.type) {
        case PrimitiveType::PRIMITIVE_CUBE: {
            m_cubeMesh.draw();
            break;
        }
        case PrimitiveType::PRIMITIVE_CONE: {
            m_coneMesh.draw();
            break;
        }
        case PrimitiveType::PRIMITIVE_CYLINDER: {
            m_cylinderMesh.draw();
            break;
        }
        case PrimitiveType::PRIMITIVE_SPHERE: {
            m_sphereMesh.draw();
            break;
        }
        default:
            break;
        }
    }

    glUseProgram(0);

    // PASS 2: Render HDR texture to original framebuffer
    glBindFramebuffer(GL_FRAMEBUFFER, outputFBO);

    glViewport(viewport[0], viewport[1],
               viewport[2], viewport[3]);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glDisable(GL_DEPTH_TEST);

    paintTexture(m_fbo_texture);

    glEnable(GL_DEPTH_TEST);
}

void Realtime::makeFBO() {

    GLint previousFBO;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &previousFBO);

    // Create HDR color texture
    glGenTextures(1, &m_fbo_texture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_fbo_texture);

    glTexImage2D(GL_TEXTURE_2D,
                 0,
                 GL_RGB16F,
                 m_fbo_width,
                 m_fbo_height,
                 0,
                 GL_RGB,
                 GL_FLOAT,
                 nullptr);

    glTexParameteri(GL_TEXTURE_2D,
                    GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D,
                    GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D,
                    GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);

    glTexParameteri(GL_TEXTURE_2D,
                    GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glBindTexture(GL_TEXTURE_2D, 0);

    // Create depth and stencil buffer
    glGenRenderbuffers(1, &m_fbo_renderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, m_fbo_renderbuffer);

    glRenderbufferStorage(GL_RENDERBUFFER,
                          GL_DEPTH24_STENCIL8,
                          m_fbo_width,
                          m_fbo_height);

    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    // Create framebuffer
    glGenFramebuffers(1, &m_fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);

    // Attach color texture
    glFramebufferTexture2D(GL_FRAMEBUFFER,
                           GL_COLOR_ATTACHMENT0,
                           GL_TEXTURE_2D,
                           m_fbo_texture,
                           0);

    // Attach depth and stencil buffer
    glFramebufferRenderbuffer(GL_FRAMEBUFFER,
                              GL_DEPTH_STENCIL_ATTACHMENT,
                              GL_RENDERBUFFER,
                              m_fbo_renderbuffer);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER)
        != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "HDR framebuffer incomplete!" << std::endl;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, previousFBO);
}

void Realtime::paintTexture(GLuint texture) {

    glUseProgram(m_texture_shader);

    glUniform1f(
        glGetUniformLocation(m_texture_shader, "exposure"),
        settings.exposure
        );

    glUniform1f(
        glGetUniformLocation(m_texture_shader, "bloomStrength"),
        settings.bloomStrength
        );

    glUniform1i(
        glGetUniformLocation(m_texture_shader, "screenTexture"),
        0
        );

    glBindVertexArray(m_fullscreen_vao);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    glDrawArrays(GL_TRIANGLES, 0, 6);

    glBindTexture(GL_TEXTURE_2D, 0);
    glBindVertexArray(0);
    glUseProgram(0);
}


void Realtime::resizeGL(int w, int h) {
    // Tells OpenGL how big the screen is
    m_devicePixelRatio = devicePixelRatio();

    glViewport(0, 0, size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio);

    // Students: anything requiring OpenGL calls when the program starts should be done here
    if (m_cameraInitialized) {
        m_camera.updateProjectionMatrix(w, h);
    }

    glDeleteTextures(1, &m_fbo_texture);
    glDeleteRenderbuffers(1, &m_fbo_renderbuffer);
    glDeleteFramebuffers(1, &m_fbo);

    m_fbo_width = width() * m_devicePixelRatio;
    m_fbo_height = height() * m_devicePixelRatio;

    makeFBO();
}

void Realtime::sceneChanged() {

    SceneParser::parse(settings.sceneFilePath, m_renderData);

    m_camera = Camera(
        m_renderData.cameraData,
        width(),
        height()
        );

    m_cameraInitialized = true;

    update(); // asks for a PaintGL() call to occur
}

void Realtime::settingsChanged() {

    if (!isValid()) {
        return;
    }

    Cube cube;
    Sphere sphere;
    Cylinder cylinder;
    Cone cone;

    cube.updateParams(settings.shapeParameter1);
    sphere.updateParams(settings.shapeParameter1, settings.shapeParameter2);
    cylinder.updateParams(settings.shapeParameter1, settings.shapeParameter2);
    cone.updateParams(settings.shapeParameter1, settings.shapeParameter2);

    makeCurrent();

    m_cubeMesh.upload(cube.generateShape());
    m_sphereMesh.upload(sphere.generateShape());
    m_cylinderMesh.upload(cylinder.generateShape());
    m_coneMesh.upload(cone.generateShape());

    doneCurrent();

    if (m_cameraInitialized) {
        m_camera.updateProjectionMatrix(width(), height());
    }

    update(); // asks for a PaintGL() call to occur
}

// ================== Camera Movement!

void Realtime::keyPressEvent(QKeyEvent *event) {
    m_keyMap[Qt::Key(event->key())] = true;
}

void Realtime::keyReleaseEvent(QKeyEvent *event) {
    m_keyMap[Qt::Key(event->key())] = false;
}

void Realtime::mousePressEvent(QMouseEvent *event) {
    if (event->buttons().testFlag(Qt::LeftButton)) {
        m_mouseDown = true;
        m_prev_mouse_pos = glm::vec2(event->position().x(), event->position().y());
    }
}

void Realtime::mouseReleaseEvent(QMouseEvent *event) {
    if (!event->buttons().testFlag(Qt::LeftButton)) {
        m_mouseDown = false;
    }
}

void Realtime::mouseMoveEvent(QMouseEvent *event) {
    if (m_mouseDown) {
        int posX = event->position().x();
        int posY = event->position().y();
        int deltaX = posX - m_prev_mouse_pos.x;
        int deltaY = posY - m_prev_mouse_pos.y;
        m_prev_mouse_pos = glm::vec2(posX, posY);

        // Use deltaX and deltaY here to rotate

        m_camera.rotate(glm::vec3(0,1,0), -deltaX * 0.003f);
        m_camera.rotate(glm::normalize(glm::cross(m_camera.getLook(), m_camera.getUp())), -deltaY * 0.003f);

        update(); // asks for a PaintGL() call to occur
    }
}

void Realtime::timerEvent(QTimerEvent *event) {
    int elapsedms   = m_elapsedTimer.elapsed();
    float deltaTime = elapsedms * 0.001f;
    m_elapsedTimer.restart();

    // Use deltaTime and m_keyMap here to move around

    float speed = 5.0f * deltaTime;

    if (m_keyMap[Qt::Key_W]) {
        glm::vec3 look = glm::normalize(glm::vec3(m_camera.getLook()));
        m_camera.move(speed * look);
    }
    if (m_keyMap[Qt::Key_S]) {
        glm::vec3 look = -glm::normalize(glm::vec3(m_camera.getLook()));
        m_camera.move(speed * look);
    }
    if (m_keyMap[Qt::Key_A]) {
        glm::vec3 perp = -glm::normalize(glm::cross(m_camera.getLook(), m_camera.getUp()));
        m_camera.move(speed * perp);
    }
    if (m_keyMap[Qt::Key_D]) {
        glm::vec3 perp = glm::normalize(glm::cross(m_camera.getLook(), m_camera.getUp()));
        m_camera.move(speed * perp);
    }
    if (m_keyMap[Qt::Key_Space]) {
        m_camera.move(speed * glm::vec3(0,1,0));
    }
    if (m_keyMap[Qt::Key_Control]) {
        m_camera.move(speed * glm::vec3(0,-1,0));
    }

    update(); // asks for a PaintGL() call to occur
}

// DO NOT EDIT
void Realtime::saveViewportImage(std::string filePath) {

    QImage image = grabFramebuffer();

    QString qFilePath = QString::fromStdString(filePath);

    if (!image.save(qFilePath)) {
        std::cerr << "Failed to save image to "
                  << filePath << std::endl;
    }
}
