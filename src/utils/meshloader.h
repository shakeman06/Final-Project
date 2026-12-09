#pragma once

#include <vector>
#include <string>
#include <glm/glm.hpp>

// One piece of an OBJ that shares a material
struct MeshPart {
    std::vector<float> data;
    bool hasMat = false;
    glm::vec3 kd{0.f}, ks{0.f};
    float ns = 10.f;
};

// Loads OBJ, split by material
std::vector<MeshPart> loadMeshParts(const std::string &path);