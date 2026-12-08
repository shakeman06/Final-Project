#include "realtime.h"

#include <QCoreApplication>
#include <QMouseEvent>
#include <QKeyEvent>
#include <algorithm>
#include <iostream>
#include "settings.h"
#include "camera.h"
#include "shaderloader.h"
#include "gl/shadersetter.h"
#include "gl/particle.h"
#include "lsystem/lsystemoperation.h"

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
    m_keyMap[Qt::Key_Space]   = false;

    // If you must use this function, do not edit anything above this
}

void Realtime::finish() {
    killTimer(m_timer);
    this->makeCurrent();

    // Students: anything requiring OpenGL calls when the program exits should be done here
    m_meshes.finish();
    clearPlants();

    glDeleteProgram(m_shader);
    m_post.finish();
    m_ascii.finish();
    m_bloom.finish();

    m_particles.finish();
    glDeleteProgram(m_particleShader);

    this->doneCurrent();
}

void Realtime::initializeGL() {
    // set scenefile path
    settings.sceneFilePath = "scenefiles/gearup/lsystem_both.json";

    updateRenderSize(width(), height());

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
    glViewport(0, 0, m_renderSize.width(), m_renderSize.height());

    // Students: anything requiring OpenGL calls when the program starts should be done here
    m_meshes.initialize();
    m_meshes.updateParams(settings.shapeParameter1, settings.shapeParameter2);

    m_shader = ShaderLoader::createShaderProgram(":/resources/shaders/default.vert", ":/resources/shaders/default.frag");
    m_ascii.initialize();
    m_ascii.resize(m_renderSize.width(), m_renderSize.height());
    m_post.initialize(m_renderSize.width(), m_renderSize.height(), defaultFramebufferObject(), m_ascii);
    m_bloom.initialize(m_renderSize.width(), m_renderSize.height());
    updatePostProcessingSettings();

    m_particleShader = ShaderLoader::createShaderProgram(":/resources/shaders/particle.vert",
                                                         ":/resources/shaders/particle.frag");

    m_particles.initialize(5000);
    sceneChanged();
}

void Realtime::paintGL() {
    GLint prevFBO, prevReadFBO, viewport[4];
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFBO);
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &prevReadFBO);
    glGetIntegerv(GL_VIEWPORT, viewport);

    glBindFramebuffer(GL_FRAMEBUFFER, m_post.getFBO());
    glViewport(0, 0, m_renderSize.width(), m_renderSize.height());
    glClearColor(0.f, 0.f, 0.f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // Bind the shader
    glUseProgram(m_shader);

    // set in shadersetter
    ShaderSetter::setCamera(m_shader, camera.getViewMatrix(),
                              camera.getProjectionMatrix(), glm::vec3(camera.getPosition()));
    ShaderSetter::setGlobals(m_shader, renderData.globalData);
    ShaderSetter::setLights(m_shader, renderData.lights);

    drawShapes(renderData.shapes);

    for (const PlantRenderer &plant : m_plants) {
        plant.paint(m_shader);
    }

    // particle shader
    glUseProgram(m_particleShader);
    ShaderSetter::setCamera(m_particleShader, camera.getViewMatrix(),
                            camera.getProjectionMatrix(), glm::vec3(camera.getPosition()));

    const GLboolean blendEnabled = glIsEnabled(GL_BLEND);
    GLint srcRGB, dstRGB, srcAlpha, dstAlpha, equationRGB, equationAlpha;
    GLboolean depthWrite;
    glGetIntegerv(GL_BLEND_SRC_RGB, &srcRGB);
    glGetIntegerv(GL_BLEND_DST_RGB, &dstRGB);
    glGetIntegerv(GL_BLEND_SRC_ALPHA, &srcAlpha);
    glGetIntegerv(GL_BLEND_DST_ALPHA, &dstAlpha);
    glGetIntegerv(GL_BLEND_EQUATION_RGB, &equationRGB);
    glGetIntegerv(GL_BLEND_EQUATION_ALPHA, &equationAlpha);
    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthWrite);

    glEnable(GL_BLEND);
    glBlendEquation(GL_FUNC_ADD);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);
    m_particles.paint(m_particleShader);
    glDepthMask(depthWrite);
    glBlendFuncSeparate(srcRGB, dstRGB, srcAlpha, dstAlpha);
    glBlendEquationSeparate(equationRGB, equationAlpha);

    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    GLuint texture = m_post.getTexture();
    if (settings.bloomEnabled) {
        texture = m_bloom.apply(texture);
    }
    texture = m_post.applyPingPong(texture, m_ascii);

    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, prevFBO);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, prevReadFBO);
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    m_post.present(texture);
    glEnable(GL_DEPTH_TEST);
    if (blendEnabled) glEnable(GL_BLEND);
}

void Realtime::drawShapes(const std::vector<RenderShapeData> &shapes) {
    // for each shape in scene
    for (const RenderShapeData &obj : shapes) {
        // genertaed with Claude (start)
        PrimitiveType type = obj.primitive.type;
        if (!m_meshes.has(type)) continue;   // skip .obj meshes, etc.
        // genertaed with Claude (end)

        ShaderSetter::setObject(m_shader, obj.ctm, obj.primitive.material);

        m_meshes.paint(type);
    }
}

void Realtime::updateRenderSize(int width, int height) {
    const qreal dpr = devicePixelRatioF();
    m_renderSize = QSize(std::max(1, qRound(width * dpr)), std::max(1, qRound(height * dpr)));
}

void Realtime::resizeGL(int w, int h) {
    updateRenderSize(w, h);
    glViewport(0, 0, m_renderSize.width(), m_renderSize.height());
    camera.setDimensions(w, h);
    camera.setProjectionMatrix();
    m_post.resize(m_renderSize.width(), m_renderSize.height(), defaultFramebufferObject());
    m_ascii.resize(m_renderSize.width(), m_renderSize.height());
    m_bloom.resize(m_renderSize.width(), m_renderSize.height());
}

void Realtime::updatePostProcessingSettings() {
    m_bloom.setThreshold(settings.bloomThreshold);
    m_bloom.setIntensity(settings.bloomIntensity);
    m_ascii.setCellSize(settings.asciiCellSize);
    m_ascii.setColor(settings.asciiColor);
    m_post.configure(settings.toneMappingEnabled, settings.exposure, settings.asciiEnabled);
}

void Realtime::sceneChanged() {
    // generated with Claude (start)
    if (!SceneParser::parse(settings.sceneFilePath, renderData)) {
        std::cerr << "Failed to load scene: " << settings.sceneFilePath << std::endl;
        return;
    }
    // generated with Claude (end)

    // particle emitters: every primitive marked "emitter": true
    std::vector<ParticleEmitter> emitters;
    for (const RenderShapeData &s : renderData.shapes) {
        if (!s.primitive.isEmitter) continue;
        emitters.push_back({ s.primitive.type,
                            s.ctm,
                            glm::inverse(glm::transpose(glm::mat3(s.ctm))) });
    }
    m_particles.setEmitters(emitters);
    std::cout << "particle emitters: " << emitters.size() << std::endl;   // temporary check

    makeCurrent();
    clearPlants();
    buildPlants();

    // set camera
    camera = Camera(renderData.cameraData, size().width(), size().height());

    update(); // asks for a PaintGL() call to occur
}

/**
 * @brief rebuild plants whenever plant setting changes
 */
void Realtime::buildPlants() {
    clearPlants();
    m_lastIterations = settings.iterations;

    // check for l systems
    for (const RenderShapeData &s : renderData.shapes) {
        if (s.primitive.type == PrimitiveType::PRIMITIVE_LSYSTEM) {

            LSystemType type;

            // check that l system exists
            if (!LSystems::fromName(s.primitive.lsystem, type)) {
                std::cerr << "Unknown L-system \"" << s.primitive.lsystem << "\"" << std::endl;
                continue;
            }

            // generate tree
            LSystemStateManager state;
            state.setPreset(LSystems::get(type));

            int clampIterations = std::clamp(settings.iterations, 1, 8);
            state.setIterations(clampIterations);
            state.setPlacement(glm::vec3(0.f), 1.f);
            state.update();

            // bake tree using ctm
            m_plants.emplace_back();
            m_plants.back().initialize();
            m_plants.back().bake(state.getShapes(), s.ctm);
        }
    }
}

void Realtime::settingsChanged() {
    camera.setProjectionMatrix();

    this->makeCurrent();
    // update mesh params
    m_meshes.updateParams(settings.shapeParameter1, settings.shapeParameter2);

    updatePostProcessingSettings();

    // update lsystem params, rebuild if changed
    if (settings.iterations != m_lastIterations) {
        buildPlants();
    }

    update(); // asks for a PaintGL() call to occur
}

void Realtime::clearPlants() {
    for (PlantRenderer &plant : m_plants) {
        plant.finish();     // delete each plant's VAO/VBOs
    }
    m_plants.clear();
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
        float sensitivity = 0.01f;

        glm::vec3 worldAxis = glm::vec3(0., 1., 0.);

        // mouseX
        camera.rotate(worldAxis, -deltaX * sensitivity);

        // mouseY
        glm::vec3 right = glm::normalize(glm::cross(camera.getLook(), camera.getUp()));
        camera.rotate(right, -deltaY * sensitivity);

        update(); // asks for a PaintGL() call to occur
    }
}

void Realtime::timerEvent(QTimerEvent *event) {
    int elapsedms   = m_elapsedTimer.elapsed();
    float deltaTime = elapsedms * 0.001f;
    m_elapsedTimer.restart();

    m_particles.update(deltaTime, settings.density, settings.life);

    // Use deltaTime and m_keyMap here to move around
    float speed = 5.0f * deltaTime;

    glm::vec3 look = camera.getLook();
    glm::vec3 up = camera.getUp();
    glm::vec3 right = glm::normalize(glm::cross(look, up));
    glm::vec3 worldUp(0.f, 1.f, 0.f);

    glm::vec3 offset = glm::vec3(0.f);

    if (m_keyMap[Qt::Key_W]) {
        offset += look;
    }
    if (m_keyMap[Qt::Key_S]) {
        offset -= look;
    }
    if (m_keyMap[Qt::Key_A]) {
        offset -= right;
    }
    if (m_keyMap[Qt::Key_D]) {
        offset += right;
    }
    if (m_keyMap[Qt::Key_Space]) {
        offset += worldUp;
    }
    if (m_keyMap[Qt::Key_Control]) {
        offset -= worldUp;
    }

    // if soemthing moves/changes
    if (offset != glm::vec3(0.f)) {
        camera.translate(offset * speed);
    }

    update(); // asks for a PaintGL() call to occur
}

// DO NOT EDIT
void Realtime::saveViewportImage(std::string filePath) {
    // Make sure we have the right context and everything has been drawn
    makeCurrent();

    GLint previousDrawFBO, previousReadFBO, previousViewport[4];
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previousDrawFBO);
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previousReadFBO);
    glGetIntegerv(GL_VIEWPORT, previousViewport);
    const int fixedWidth = m_renderSize.width();
    const int fixedHeight = m_renderSize.height();

    GLuint fbo, texture;
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, fixedWidth, fixedHeight,
                 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
    glBindTexture(GL_TEXTURE_2D, 0);

    QImage image;
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE) {
        glViewport(0, 0, fixedWidth, fixedHeight);
        paintGL();

        image = QImage(fixedWidth, fixedHeight, QImage::Format_RGBA8888);
        glReadPixels(0, 0, fixedWidth, fixedHeight, GL_RGBA, GL_UNSIGNED_BYTE, image.bits());
    } else {
        std::cerr << "Error: Image capture framebuffer is incomplete" << std::endl;
    }

    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, previousDrawFBO);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, previousReadFBO);
    glViewport(previousViewport[0], previousViewport[1], previousViewport[2], previousViewport[3]);
    glDeleteTextures(1, &texture);
    glDeleteFramebuffers(1, &fbo);

    if (!image.isNull() && !image.mirrored().save(QString::fromStdString(filePath))) {
        std::cerr << "Failed to save image to " << filePath << std::endl;
    }
}
