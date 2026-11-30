#pragma once // copied in from ray

#include <glm/glm.hpp>
#include <utils/sceneparser.h>

// A class representing a virtual camera.

// Feel free to make your own design choices for Camera class, the functions below are all optional / for your convenience.
// You can either implement and use these getters, or make your own design.
// If you decide to make your own design, feel free to delete these as TAs won't rely on them to grade your assignments.

class Camera {
public:
    Camera() = default;
    // Returns the view matrix for the current camera settings.
    Camera(const SceneCameraData &sceneData, int width, int height);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getInverseMatrix() const;
    glm::mat4 getProjectionMatrix() const;

    // Returns the aspect ratio of the camera.
    float getAspectRatio() const;

    // Returns the height angle of the camera in RADIANS.
    float getHeightAngle() const;

    // getters
    glm::vec3 getLook() const;
    glm::vec3 getUp() const;

    // moving view
    void translate(glm::vec3 delta);
    void rotate(glm::vec3 axis, float angle);

    // return position
    glm::vec3 getPosition() const;

    // set new dimensions
    void setDimensions(int width, int height);
    void setProjectionMatrix();

private:
    // variables
    int viewWidth;
    int viewHeight;
    float heightAngle;
    float aspect;

    SceneCameraData m_sceneData;

    glm::mat4 viewMatrix;
    glm::mat4 viewMatrixInverse;
    glm::mat4 projectionMatrix;

    glm::vec3 pos;
    glm::vec3 look;
    glm::vec3 up;

    glm::mat4 calcViewMatrix() const;
    glm::mat4 calcProjectionMatrix() const;
};

