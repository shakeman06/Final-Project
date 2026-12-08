#include "Sphere.h"

void Sphere::updateParams(int param1, int param2) {
    m_vertexData = std::vector<float>();
    m_param1 = param1;
    m_param2 = param2;
    setVertexData();
}

void Sphere::makeTile(glm::vec3 topLeft,
                      glm::vec3 topRight,
                      glm::vec3 bottomLeft,
                      glm::vec3 bottomRight) {
    // Task 5: Implement the makeTile() function for a Sphere
    // Note: this function is very similar to the makeTile() function for Cube,
    //       but the normals are calculated in a different way!
    glm::vec3 n1(glm::normalize(topLeft));
    glm::vec3 n2(glm::normalize(topRight));
    glm::vec3 n3(glm::normalize(bottomLeft));
    glm::vec3 n4(glm::normalize(bottomRight));
    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, n1);
    insertVec3(m_vertexData, bottomLeft);
    insertVec3(m_vertexData, n3);
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, n4);

    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, n1);
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, n4);
    insertVec3(m_vertexData, topRight);
    insertVec3(m_vertexData, n2);
}

void Sphere::makeWedge(float currentTheta, float nextTheta) {
    // Task 6: create a single wedge of the sphere using the
    //         makeTile() function you implemented in Task 5
    // Note: think about how param 1 comes into play here!
    float phi = glm::radians(180.f / m_param1);
    for(int i = 0; i < m_param1; i++){
        glm::vec3 tl(0.5f * glm::sin(phi * i) * glm::cos(currentTheta),
                     0.5f * glm::cos(phi * i),
                     -0.5f * glm::sin(phi * i) * glm::sin(currentTheta));

        glm::vec3 tr(0.5f * glm::sin(phi * i) * glm::cos(nextTheta),
                     0.5f * glm::cos(phi * i),
                     -0.5f * glm::sin(phi * i) * glm::sin(nextTheta));

        glm::vec3 bl(0.5f * glm::sin(phi * (i + 1)) * glm::cos(currentTheta),
                     0.5f * glm::cos(phi * (i + 1)),
                     -0.5f * glm::sin(phi * (i + 1)) * glm::sin(currentTheta));

        glm::vec3 br(0.5f * glm::sin(phi * (i + 1)) * glm::cos(nextTheta),
                     0.5f * glm::cos(phi * (i + 1)),
                     -0.5f * glm::sin(phi * (i + 1)) * glm::sin(nextTheta));

        makeTile(tl,tr,bl,br);
    }

}

void Sphere::makeSphere() {
    // Task 7: create a full sphere using the makeWedge() function you
    //         implemented in Task 6
    // Note: think about how param 2 comes into play here!
    float theta = glm::radians(360.f / m_param2);
    for(int i = 0; i < m_param2; i++){
        makeWedge(i * theta, i * theta + theta);
    }
}

void Sphere::setVertexData() {
    // Uncomment these lines to make a wedge for Task 6, then comment them out for Task 7:

    // float thetaStep = glm::radians(360.f / m_param2);
    // float currentTheta = 0 * thetaStep;
    // float nextTheta = 1 * thetaStep;
    // makeWedge(currentTheta, nextTheta);

    // Uncomment these lines to make sphere for Task 7:

    if(m_param2 < 3) m_param2 = 3;
    if(m_param1 < 2) m_param1 = 2;

    makeSphere();
}

// Inserts a glm::vec3 into a vector of floats.
// This will come in handy if you want to take advantage of vectors to build your shape!
void Sphere::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}
