#pragma once

#include "utils/scenedata.h"
#include <glm/glm.hpp>

// A class representing a virtual camera.

// Feel free to make your own design choices for Camera class, the functions below are all optional / for your convenience.
// You can either implement and use these getters, or make your own design.
// If you decide to make your own design, feel free to delete these as TAs won't rely on them to grade your assignments.

class Camera {
public:

    Camera();
    Camera(SceneCameraData camera_data, int width, int height);
    glm::mat4 getViewMatrix() {return m_viewmatrix;}
    glm::mat4 getProjectionMatrix() {return m_projectionMatrix;}

    void updateViewMatrix();
    void updateProjectionMatrix(int width, int height);

    void move(glm::vec3 d);
    void rotate(glm::vec3 axis, float theta);

    glm::vec3 getLook() const;
    glm::vec3 getUp() const;



private:
    SceneCameraData m_cameradata;
    float m_heightAngle;
    glm::mat4 m_viewmatrix;
    glm::mat4 m_inverseMatrix;
    glm::mat4 m_projectionMatrix;
};
