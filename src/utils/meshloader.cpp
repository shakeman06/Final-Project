#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"
#include "meshloader.h"

#include <algorithm>
#include <iostream>

std::vector<float> loadMesh(const std::string &path) {
    std::vector<float> out;

    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> mats;
    std::string warn, err;

    bool passed = tinyobj::LoadObj(&attrib, &shapes, &mats, &warn, &err, path.c_str());
    if (!err.empty()) std::cout << "tinyobj error: " << err << std::endl;
    if (!passed) return out;

    // part 2: position + normal per vertex
    for (const auto &shape : shapes) {
        for (const auto &index : shape.mesh.indices) {
            int v = index.vertex_index;
            int n = index.normal_index;

            out.push_back(attrib.vertices[3 * v + 0]);
            out.push_back(attrib.vertices[3 * v + 1]);
            out.push_back(attrib.vertices[3 * v + 2]);

            if (n >= 0) {
                out.push_back(attrib.normals[3 * n + 0]);
                out.push_back(attrib.normals[3 * n + 1]);
                out.push_back(attrib.normals[3 * n + 2]);
            } else {
                out.push_back(0.f);
                out.push_back(1.f);
                out.push_back(0.f);
            }
        }
    }

    // part 3: center and scale to a unit cube
    if (out.empty()) return out;

// generated with Claude (start)
    float lo[3] = {out[0], out[1], out[2]};
    float hi[3] = {out[0], out[1], out[2]};
    for (size_t i = 0; i < out.size(); i += 6) {
        for (int a = 0; a < 3; a++) {
            lo[a] = std::min(lo[a], out[i + a]);
            hi[a] = std::max(hi[a], out[i + a]);
        }
    }

    float maxExtent = std::max(hi[0] - lo[0], std::max(hi[1] - lo[1], hi[2] - lo[2]));
    float s = maxExtent > 0.f ? 1.f / maxExtent : 1.f;

    for (size_t i = 0; i < out.size(); i += 6) {
        for (int a = 0; a < 3; a++) {
            out[i + a] = (out[i + a] - (lo[a] + hi[a]) * 0.5f) * s;
        }
    }
// generated with Claude (end)

    return out;
}