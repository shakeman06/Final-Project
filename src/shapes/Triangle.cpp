#include "Triangle.h"

void Triangle::updateParams() {
    m_vertexData = std::vector<float>();
    setVertexData();
}

void Triangle::setVertexData() {
    // Task 1: update m_vertexData with the vertices and normals
    //         needed to tesselate a triangle
    glm::vec3 topLeft(-0.5f,  0.5f, 0.0f);
    glm::vec3 bottomLeft(-0.5f, -0.5f, 0.0f);
    glm::vec3 bottomRight( 0.5f, -0.5f, 0.0f);

    // All three points lie in the z = 0 plane, so the normal points along +z (toward the viewer)
    glm::vec3 normal = glm::normalize(glm::cross(bottomLeft - topLeft, bottomRight - topLeft));

    // Counter-clockwise order as seen from the front: top-left -> bottom-left -> bottom-right
    insertVec3(m_vertexData, topLeft);     insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, bottomLeft);  insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, bottomRight); insertVec3(m_vertexData, normal);

}

// Inserts a glm::vec3 into a vector of floats.
// This will come in handy if you want to take advantage of vectors to build your shape!
void Triangle::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}
