#include "Cylinder.h"

void Cylinder::updateParams(int param1, int param2) {
    m_vertexData = std::vector<float>();
    m_param1 = param1;
    m_param2 = param2;
    setVertexData();
}


void Cylinder::makeCapSlice(float currentTheta, float nextTheta){

    glm::vec3 normal(0.f, -1.f, 0.f);

    auto addVertex = [&](glm::vec3 pt) {
        insertVec3(m_vertexData, pt);
        insertVec3(m_vertexData, normal);
    };

    for (int i = 0; i < m_param1; i++) {
        float r0 = 0.5f * float(i) / m_param1;
        float r1 = 0.5f * float(i + 1) / m_param1;

        for(int k = 0; k < 2; k++) {

            int s = (k == 0) ? 1: -1;

            normal = glm::vec3(0.f, -float(s), 0.f);

            glm::vec3 a(r0 * glm::cos(currentTheta), -0.5f * s, r0 * glm::sin(currentTheta));
            glm::vec3 b(r1 * glm::cos(currentTheta), -0.5f * s, r1 * glm::sin(currentTheta));
            glm::vec3 c(r0 * glm::cos(nextTheta), -0.5f * s, r0 * glm::sin(nextTheta));
            glm::vec3 d(r1 * glm::cos(nextTheta), -0.5f * s, r1 * glm::sin(nextTheta));

            if (s == -1) std::swap(b, c);

            addVertex(a);
            addVertex(b);
            addVertex(d);

            addVertex(a);
            addVertex(d);
            addVertex(c);
        }
    }
}

void Cylinder::makeSlopeSlice(float currentTheta, float nextTheta){
    // Task 9: create a single sloped face using your make
    //         tile function(s)
    // Note: think about how param 1 comes into play here!

    auto calcNorm = [](glm::vec3 pt) {
        return glm::normalize(glm::vec3(
            2.f * pt.x,
            0.f,
            2.f * pt.z
            ));
    };

    float midTheta = (currentTheta + nextTheta) / 2.f;

    glm::vec3 tipNormal = glm::normalize(glm::vec3(
        glm::cos(midTheta), 0.5f, glm::sin(midTheta)
        ));

    auto addVertex = [&](glm::vec3 pt, glm::vec3 normal) {
        insertVec3(m_vertexData, pt);
        insertVec3(m_vertexData, normal);
    };

    for (int i = 0; i < m_param1; i++) {
        float y0 = -0.5f + float(i) / m_param1;
        float y1 = -0.5f + float(i + 1) / m_param1;

        float r0 = 0.5f;
        float r1 = 0.5f;

        glm::vec3 a(r0 * glm::cos(currentTheta), y0, r0 * glm::sin(currentTheta));
        glm::vec3 b(r1 * glm::cos(currentTheta), y1, r1 * glm::sin(currentTheta));
        glm::vec3 c(r0 * glm::cos(nextTheta), y0, r0 * glm::sin(nextTheta));
        glm::vec3 d(r1 * glm::cos(nextTheta), y1, r1 * glm::sin(nextTheta));

        glm::vec3 na = calcNorm(a);
        glm::vec3 nb = calcNorm(b);
        glm::vec3 nc = calcNorm(c);
        glm::vec3 nd = calcNorm(d);

        addVertex(a, na);
        addVertex(b, nb);
        addVertex(d, nd);

        addVertex(a, na);
        addVertex(d, nd);
        addVertex(c, nc);
    }
}

void Cylinder::makeWedge(float currentTheta, float nextTheta) {

    makeCapSlice(currentTheta, nextTheta);
    makeSlopeSlice(currentTheta, nextTheta);
}

void Cylinder::setVertexData() {
    // Task 10: create a full cone using the makeWedge() function you
    //          just implemented
    // Note: think about how param 2 comes into play here!

    if (m_param1 <= 0 || m_param2 <= 0) {
        return;
    }

    if(m_param2 < 3) m_param2 = 3;

    float thetaStep = glm::radians(360.f / float(m_param2));

    for (int i = 0; i < m_param2; i++) {
        float currentTheta = float(i) * thetaStep;
        float nextTheta = float(i + 1) * thetaStep;

        makeWedge(currentTheta, nextTheta);
    }
}


// Inserts a glm::vec3 into a vector of floats.
// This will come in handy if you want to take advantage of vectors to build your shape!
void Cylinder::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}
