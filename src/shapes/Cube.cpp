#include "Cube.h"

Cube::Cube() {
    minP1 = 1;
    minP2 = 1;
}

void Cube::makeTile(glm::vec3 topLeft,
                    glm::vec3 topRight,
                    glm::vec3 bottomLeft,
                    glm::vec3 bottomRight) {
    // Task 2: create a tile (i.e. 2 triangles) based on 4 given points.
    glm::vec3 normal = glm::normalize(glm::cross(bottomLeft - topLeft,
                                                 bottomRight - topLeft));

    // Triangle 1: topLeft, bottomLeft, bottomRight
    insertVec3(m_vertexData, topLeft);     insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, bottomLeft);  insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, bottomRight); insertVec3(m_vertexData, normal);

    // Triangle 2: topLeft, bottomRight, topRight
    insertVec3(m_vertexData, topLeft);     insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, bottomRight); insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, topRight);    insertVec3(m_vertexData, normal);
}

void Cube::makeFace(glm::vec3 topLeft,
                    glm::vec3 topRight,
                    glm::vec3 bottomLeft,
                    glm::vec3 bottomRight) {
    // Task 3: create a single side of the cube out of the 4
    //         given points and makeTile()
    glm::vec3 stepRight = (topRight - topLeft) / float(m_param1);
    glm::vec3 stepDown  = (bottomLeft - topLeft) / float(m_param1);

    for (int row = 0; row < m_param1; row++) {
        for (int col = 0; col < m_param1; col++) {
            glm::vec3 tl = topLeft + float(col) * stepRight + float(row) * stepDown;
            glm::vec3 tr = tl + stepRight;
            glm::vec3 bl = tl + stepDown;
            glm::vec3 br = tl + stepRight + stepDown;
            makeTile(tl, tr, bl, br);
        }
    }
}

void Cube::setVertexData() {
    // Uncomment these lines for Task 2, then comment them out for Task 3:

    // makeTile(glm::vec3(-0.5f,  0.5f, 0.5f),
    //          glm::vec3( 0.5f,  0.5f, 0.5f),
    //          glm::vec3(-0.5f, -0.5f, 0.5f),
    //          glm::vec3( 0.5f, -0.5f, 0.5f));

    // Uncomment these lines for Task 3:
    // Task 4: Use the makeFace() function to make all 6 sides of the cube

    makeFace(glm::vec3(-0.5f,  0.5f, 0.5f),
            glm::vec3( 0.5f,  0.5f, 0.5f),
            glm::vec3(-0.5f, -0.5f, 0.5f),
            glm::vec3( 0.5f, -0.5f, 0.5f));

    makeFace(glm::vec3( 0.5f,  0.5f, -0.5f),
            glm::vec3(-0.5f,  0.5f, -0.5f),
            glm::vec3( 0.5f, -0.5f, -0.5f),
            glm::vec3(-0.5f, -0.5f, -0.5f));

    makeFace(glm::vec3(-0.5f, 0.5f, -0.5f),
            glm::vec3(-0.5f, 0.5f, 0.5f),
            glm::vec3(-0.5f, -0.5f, -0.5f),
            glm::vec3(-0.5f, -0.5f, 0.5f));

    makeFace(glm::vec3(0.5f, 0.5f, 0.5f),
            glm::vec3(0.5f, 0.5f, -0.5f),
            glm::vec3(0.5f, -0.5f, 0.5f),
            glm::vec3(0.5f, -0.5f, -0.5f));

    makeFace(glm::vec3(-0.5f,  0.5f, -0.5f),
             glm::vec3( 0.5f,  0.5f, -0.5f),
             glm::vec3(-0.5f,  0.5f,  0.5f),
             glm::vec3( 0.5f,  0.5f,  0.5f));

    // Bottom (-y)
    makeFace(glm::vec3(-0.5f, -0.5f,  0.5f),
             glm::vec3( 0.5f, -0.5f,  0.5f),
             glm::vec3(-0.5f, -0.5f, -0.5f),
             glm::vec3( 0.5f, -0.5f, -0.5f));
}
