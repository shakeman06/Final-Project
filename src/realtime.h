#pragma once

// Defined before including GLEW to suppress deprecation messages on macOS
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
#include "camera.h"
#include "postprocessing/postprocessing.h"
#include "postprocessing/bloom.h"
#include "gl/shapemesh.h"
#include "gl/particle.h"
#include "lsystem/lsystemoperation.h"
#include "lsystem/lsystems.h"
#include "lsystem/plantrenderer.h"

class Realtime : public QOpenGLWidget
{
public:
    Realtime(QWidget *parent = nullptr);
    void finish();                                      // Called on program exit
    void sceneChanged();
    void settingsChanged();
    void saveViewportImage(std::string filePath);

public slots:
    void tick(QTimerEvent* event);                      // Called once per tick of m_timer

protected:
    void initializeGL() override;                       // Called once at the start of the program
    void paintGL() override;                            // Called whenever the OpenGL context changes or by an update() request
    void resizeGL(int width, int height) override;      // Called when window size changes

private:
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

    QSize m_renderSize;
    void updateRenderSize(int width, int height);
    void updatePostProcessingSettings();

    // mesh list/map
    Shapemesh m_meshes;
    GLuint m_particleShader = 0;
    ParticleGenerator m_particles;

    PostProcessing m_post;
    ASCII m_ascii;
    Bloom m_bloom;
    Camera camera;
    RenderData renderData;

    GLuint m_shader;

    // lsystems
    std::vector<PlantRenderer> m_plants;
    void clearPlants();
    void buildPlants();
    int m_lastIterations = 0;

    void drawShapes(const std::vector<RenderShapeData> &shapes);
};
