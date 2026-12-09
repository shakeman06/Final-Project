#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"
#include "meshloader.h"

#include <algorithm>
#include <iostream>
#include <map>

std::vector<MeshPart> loadMeshParts(const std::string &path) {
    std::vector<float> out;
    std::vector<int> faceMat;   // material id of each face

    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> mats;
    std::string warn, err;

    // the .mtl sits next to the .obj
    std::string baseDir = path.substr(0, path.find_last_of("/\\") + 1);

    bool passed = tinyobj::LoadObj(&attrib, &shapes, &mats, &warn, &err, path.c_str(), baseDir.c_str());
    if (!err.empty()) std::cout << "tinyobj error: " << err << std::endl;
    if (!passed) return {};

    // part 2: position + normal per vertex
    for (const auto &shape : shapes) {
        for (size_t i = 0; i < shape.mesh.indices.size(); i++) {
            const auto &index = shape.mesh.indices[i];
            if (i % 3 == 0) faceMat.push_back(shape.mesh.material_ids[i / 3]);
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
    if (out.empty()) return {};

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

    // split by material (18 floats per face)
    std::map<int, MeshPart> byMat;
    for (size_t f = 0; f < faceMat.size(); f++) {
        MeshPart &p = byMat[faceMat[f]];
        p.data.insert(p.data.end(), out.begin() + 18 * f, out.begin() + 18 * (f + 1));
    }
    std::vector<MeshPart> parts;
    for (auto &[id, p] : byMat) {
        if (byMat.size() > 1 && id >= 0 && id < (int)mats.size()) {   // single-material meshes keep the scene file color
            p.hasMat = true;
            p.kd = glm::vec3(mats[id].diffuse[0], mats[id].diffuse[1], mats[id].diffuse[2]);
            p.ks = glm::vec3(mats[id].specular[0], mats[id].specular[1], mats[id].specular[2]);
            p.ns = std::clamp(mats[id].shininess, 1.f, 64.f);   // Ns can be up to 1000
        }
        parts.push_back(std::move(p));
    }
    return parts;
}