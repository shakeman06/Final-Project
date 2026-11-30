#pragma once
#include <vector>
#include <glm/glm.hpp>

class shapes {
public:
    virtual ~shapes() = default;

    void updateParams(int param1, int param2);
    std::vector<float> generateShape() { return m_vertexData; }

protected:

    // genertaed with Claude (start)
    virtual void setVertexData() = 0;

    void insertVec3(std::vector<float> &data, glm::vec3 v);
    // generated with Claude (end)

    std::vector<float> m_vertexData;
    int m_param1 = 1;
    int m_param2 = 1;

    int minP1 = 1;
    int minP2 = 1;
};