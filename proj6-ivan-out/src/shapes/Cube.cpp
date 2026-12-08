#include "Cube.h"
#include <iostream>

void Cube::updateParams(int param1) {
    m_vertexData = std::vector<float>();
    m_param1 = param1;
    setVertexData();
}

void Cube::makeTile(glm::vec3 topLeft,
                    glm::vec3 topRight,
                    glm::vec3 bottomLeft,
                    glm::vec3 bottomRight) {
    glm::vec3 n = glm::normalize(glm::cross(bottomLeft - topLeft, bottomRight - topLeft));
    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, n);
    insertVec3(m_vertexData, bottomLeft);
    insertVec3(m_vertexData, n);
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, n);

    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, n);
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, n);
    insertVec3(m_vertexData, topRight);
    insertVec3(m_vertexData, n);
}

void Cube::makeFace(glm::vec3 topLeft,
                    glm::vec3 topRight,
                    glm::vec3 bottomLeft,
                    glm::vec3 bottomRight) {

    int p = m_param1;

    glm::vec3 horizontal = (topRight - topLeft) / float(p);
    glm::vec3 vertical = (bottomLeft - topLeft) / float(p);

    for (int row = 0; row < p; row++) {
        for (int col = 0; col < p; col++) {

            glm::vec3 tl = topLeft + float(col) * horizontal + float(row) * vertical;
            glm::vec3 tr = tl + horizontal;
            glm::vec3 bl = tl + vertical;
            glm::vec3 br = tl + horizontal + vertical;

            makeTile(tl, tr, bl, br);
        }
    }


}

void Cube::setVertexData() {

    float x = -0.5f;
    float y = 0.5f;
    float z = 0.5f;

    makeFace(glm::vec3(-0.5f,  0.5f,  0.5f),
             glm::vec3( 0.5f,  0.5f,  0.5f),
             glm::vec3(-0.5f, -0.5f,  0.5f),
             glm::vec3( 0.5f, -0.5f,  0.5f));

    makeFace(glm::vec3(-0.5f,  0.5f, -0.5f),
             glm::vec3(-0.5f,  0.5f,  0.5f),
             glm::vec3(-0.5f, -0.5f, -0.5f),
             glm::vec3(-0.5f, -0.5f,  0.5f));

    makeFace(glm::vec3( 0.5f,  0.5f,  0.5f),
             glm::vec3( 0.5f,  0.5f, -0.5f),
             glm::vec3( 0.5f, -0.5f,  0.5f),
             glm::vec3( 0.5f, -0.5f, -0.5f));

    makeFace(glm::vec3( 0.5f,  0.5f, -0.5f),
             glm::vec3(-0.5f,  0.5f, -0.5f),
             glm::vec3( 0.5f, -0.5f, -0.5f),
             glm::vec3(-0.5f, -0.5f, -0.5f));

    makeFace(glm::vec3(-0.5f,  0.5f, -0.5f),
             glm::vec3( 0.5f,  0.5f, -0.5f),
             glm::vec3(-0.5f,  0.5f,  0.5f),
             glm::vec3( 0.5f,  0.5f,  0.5f));

    makeFace(glm::vec3(-0.5f, -0.5f,  0.5f),
             glm::vec3( 0.5f, -0.5f,  0.5f),
             glm::vec3(-0.5f, -0.5f, -0.5f),
             glm::vec3( 0.5f, -0.5f, -0.5f));

}


void Cube::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}
