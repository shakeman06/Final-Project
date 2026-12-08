#pragma once

// Defined before including GLEW to suppress deprecation messages on macOS
#include "utils/sceneparser.h"
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif
#include <GL/glew.h>
#include <glm/glm.hpp>

#include <unordered_map>
#include <QElapsedTimer>
#include <QOpenGLWidget>
#include <QTime>
#include <QTimer>

#include "glmesh.h"
#include "camera.h"

class Realtime : public QOpenGLWidget
{
public:
    Realtime(QWidget *parent = nullptr);
    void finish();                                      // Called on program exit
    void sceneChanged();
    void settingsChanged();
    void saveViewportImage(std::string filePath);

    GLMesh m_cubeMesh;
    GLMesh m_sphereMesh;
    GLMesh m_cylinderMesh;
    GLMesh m_coneMesh;

    RenderData m_renderData;

public slots:
    void tick(QTimerEvent* event);                      // Called once per tick of m_timer

protected:
    void initializeGL() override;                       // Called once at the start of the program
    void paintGL() override;                            // Called whenever the OpenGL context changes or by an update() request
    void resizeGL(int width, int height) override;      // Called when window size changes

private:
    GLuint m_shader;

    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void timerEvent(QTimerEvent *event) override;

    // Tick Related Variables
    int m_timer;                                        // Stores timer which attempts to run ~60 times per second
    QElapsedTimer m_elapsedTimer;                       // Stores timer which keeps track of actual time between frames

    // Input Related Variables
    bool m_mouseDown = false;                           // Stores state of left mouse button
    glm::vec2 m_prev_mouse_pos;                         // Stores mouse position
    std::unordered_map<Qt::Key, bool> m_keyMap;         // Stores whether keys are pressed or not

    // Device Correction Variables
    double m_devicePixelRatio;

    Camera m_camera;

    bool m_cameraInitialized = false;

    // Post-processing shader
    GLuint m_texture_shader = 0;

    // Fullscreen quad
    GLuint m_fullscreen_vao = 0;
    GLuint m_fullscreen_vbo = 0;

    // HDR framebuffer
    GLuint m_fbo = 0;
    GLuint m_fbo_texture = 0;
    GLuint m_fbo_renderbuffer = 0;

    int m_fbo_width = 0;
    int m_fbo_height = 0;

    // Post-processing functions
    void makeFBO();
    void paintTexture(GLuint texture);
};
