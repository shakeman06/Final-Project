#include "lsystemmesher.h"
#include <algorithm>
#include <cmath>

/**
 * 1. Find the plant's bounding box, so every preset fits the same size whatever its iteration count.
 * 2. Map plant space to world space: the plant's bottom-center goes to `basePosition`.
 * 3. Add one cylinder per segment, plus a leaf at each tip.
 */
std::vector<RenderShapeData> LSystemMesher::buildShapes(const std::vector<Segment> &segments,
                                                        const LSystemPreset &preset,
                                                        glm::vec3 basePosition,
                                                        float targetHeight) {
    std::vector<RenderShapeData> shapes;
    if (segments.empty()) return shapes;

    // 1. bounding box
    glm::vec3 lo(INFINITY), hi(-INFINITY);
    for (const Segment &s : segments) {
        lo = glm::min(lo, glm::min(s.start, s.end));
        hi = glm::max(hi, glm::max(s.start, s.end));
    }
    float extent = std::max({hi.x - lo.x, hi.y - lo.y, hi.z - lo.z});
    float scale = (extent > 0.f) ? targetHeight / extent : 1.f;

    // 2. plant space -> world space
    glm::vec3 bottomCenter((lo.x + hi.x) * 0.5f, lo.y, (lo.z + hi.z) * 0.5f);
    auto toWorld = [&](glm::vec3 p) { return basePosition + (p - bottomCenter) * scale; };

    shapes.reserve(segments.size() * (preset.hasLeaves ? 2 : 1));

    // 3. cylinders and leaves
    for (const Segment &s : segments) {
        glm::vec3 a = toWorld(s.start);
        glm::vec3 b = toWorld(s.end);
        if (glm::length(b - a) < 1e-6f) continue;             // zero-length branch: skip

        float radius = s.radius * preset.trunkRadius * targetHeight;
        shapes.push_back(makeShape(PrimitiveType::PRIMITIVE_CYLINDER, preset.branchMaterial,
                                   branchMatrix(a, b, radius)));

        if (preset.hasLeaves && s.isTip) {
            shapes.push_back(makeShape(PrimitiveType::PRIMITIVE_SPHERE, preset.leafMaterial,
                                       leafMatrix(b, preset.leafSize * targetHeight)));
        }
    }

    return shapes;
}

/**
 * Scale the unit cylinder to the branch's thickness and length, rotate its y-axis onto the branch
 * direction, then move it to the branch's midpoint. All matrices are built by hand.
 */
glm::mat4 LSystemMesher::branchMatrix(glm::vec3 start, glm::vec3 end, float radius) {
    glm::vec3 dir = end - start;
    float length = glm::length(dir);
    glm::vec3 Y = dir / length;

    // any unit vector perpendicular to Y works, since the cylinder is round
    glm::vec3 helper = (std::fabs(Y.y) < 0.99f) ? glm::vec3(0.f, 1.f, 0.f) : glm::vec3(1.f, 0.f, 0.f);
    glm::vec3 X = glm::normalize(glm::cross(Y, helper));
    glm::vec3 Z = glm::cross(X, Y);                       // right-handed: X x Y = Z

    glm::mat4 R(1.f);
    R[0] = glm::vec4(X, 0.f);
    R[1] = glm::vec4(Y, 0.f);                             // cylinder's y-axis -> branch direction
    R[2] = glm::vec4(Z, 0.f);

    glm::mat4 S(1.f);
    S[0][0] = 2.f * radius;
    S[1][1] = length;
    S[2][2] = 2.f * radius;

    glm::mat4 T(1.f);
    T[3] = glm::vec4((start + end) * 0.5f, 1.f);

    return T * R * S;                                     // scale, then rotate, then move
}

glm::mat4 LSystemMesher::leafMatrix(glm::vec3 center, float diameter) {
    glm::mat4 m(1.f);
    m[0][0] = diameter;
    m[1][1] = diameter;
    m[2][2] = diameter;
    m[3] = glm::vec4(center, 1.f);                        // scale, then move
    return m;
}

RenderShapeData LSystemMesher::makeShape(PrimitiveType type, const SceneMaterial &material,
                                         const glm::mat4 &ctm) {
    RenderShapeData shape;
    shape.primitive.type = type;
    shape.primitive.material = material;
    shape.ctm = ctm;
    return shape;
}
