#include <stdexcept>
#include "camera.h"
#include "settings.h"
#include <cmath>

Camera::Camera() {}

Camera::Camera(SceneCameraData camera_data, int width, int height)
    : m_cameradata(camera_data)
{
    updateViewMatrix();
    updateProjectionMatrix(width, height);
}

void Camera::updateViewMatrix() {
    glm::vec3 pos = m_cameradata.pos;
    glm::vec3 up = m_cameradata.up;
    glm::vec3 look = m_cameradata.look;
    glm::vec3 w = glm::normalize(-look);
    glm::vec3 v = glm::normalize((up-(glm::dot(up,w))*w));
    glm::vec3 u = glm::cross(v,w);
    glm::mat4 m_t = glm::mat4(1,0,0,0,
                              0,1,0,0,
                              0,0,1,0,
                              -pos[0],-pos[1],-pos[2],1);
    glm::mat4 m_r = glm::mat4(u[0],v[0],w[0],0,
                              u[1],v[1],w[1],0,
                              u[2],v[2],w[2],0,
                              0,0,0,1);
    m_viewmatrix = m_r * m_t;
    m_inverseMatrix = glm::inverse(m_viewmatrix);
}

void Camera::updateProjectionMatrix(int width, int height) {
    float n = settings.nearPlane;
    float f = settings.farPlane;
    float c = -n/f;

    float theta_h = m_cameradata.heightAngle;
    float aspectRatio = float(width) / float(height);

    float theta_w = 2.f * std::atan(
                        aspectRatio * std::tan(theta_h / 2.f)
                        );

    glm::mat4 m_s = glm::mat4(1,0,0,0,
                              0,1,0,0,
                              0,0,-2,0,
                              0,0,-1,1);
    glm::mat4 m_pp = glm::mat4(1,0,0,0,
                               0,1,0,0,
                               0,0,1/(1+c),-1,
                               0,0,-c/(1+c),0);
    glm::mat4 m_d = glm::mat4(1/(f*std::tan(theta_w/2)),0,0,0,
                              0,1/(f*std::tan(theta_h/2)),0,0,
                              0,0,1/f,0,
                              0,0,0,1);

    m_projectionMatrix = m_s * m_pp * m_d;
}

void Camera::move(glm::vec3 d) {
    m_cameradata.pos += glm::vec4(d, 0.0f);
    updateViewMatrix();
}

void Camera::rotate(glm::vec3 axis, float theta) {
    axis = glm::normalize(axis);

    float x = axis.x;
    float y = axis.y;
    float z = axis.z;

    float c = std::cos(theta);
    float s = std::sin(theta);
    float t = 1.0f - c;

    glm::mat3 rotation = glm::mat3(
        c + x*x*t,   y*x*t + z*s,  z*x*t - y*s,
        x*y*t - z*s, c + y*y*t,    z*y*t + x*s,
        x*z*t + y*s, y*z*t - x*s,  c + z*z*t
        );

    glm::vec3 look = rotation * glm::vec3(m_cameradata.look);
    glm::vec3 up = rotation * glm::vec3(m_cameradata.up);

    m_cameradata.look = glm::vec4(look, 0.0f);
    m_cameradata.up = glm::vec4(up, 0.0f);

    updateViewMatrix();
}

glm::vec3 Camera::getLook() const {
    return glm::vec3(m_cameradata.look);
}

glm::vec3 Camera::getUp() const {
    return glm::vec3(m_cameradata.up);
}
