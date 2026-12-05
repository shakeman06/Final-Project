#ifndef PLANTRENDERER_H
#define PLANTRENDERER_H

#include "gl/meshrenderer.h"
#include "utils/sceneparser.h"
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

// Draws one L-system plant with its own VAO/VBOs ("baked" geometry).
// Every branch cylinder (and leaf sphere) is copied into one vertex list, already moved into place
// by its CTM, so the whole plant draws in one call for branches + one call for leaves.
class PlantRenderer {
public:
    // Create the branch and leaf VAO/VBOs. Call once, in initializeGL().
    void initialize();

    // Combine the plant's shapes into one mesh per material and upload it. Call after the plant
    // is generated or changes (not every frame). Needs a current GL context.
    void bake(const std::vector<RenderShapeData> &shapes);

    // Draw the plant with the Phong shader. The shader must already be in use, with the camera,
    // global and light uniforms set.
    void paint(GLuint shader) const;

    // Delete the VAO/VBOs. Call from finish().
    void finish();

    // back l system into mesh
    void bake(const std::vector<RenderShapeData> &shapes, const glm::mat4 &objCtm);


private:
    // Appends `unitMesh` (position + normal, 6 floats per vertex) once for every shape of `type`,
    // with that shape's CTM applied to positions and its normal matrix applied to normals.
    static std::vector<float> bakeShapes(const std::vector<RenderShapeData> &shapes, PrimitiveType type,
                                         const std::vector<float> &unitMesh, const glm::mat4 &objCtm);

    MeshRenderer m_branches;
    MeshRenderer m_leaves;

    SceneMaterial m_branchMaterial{};
    SceneMaterial m_leafMaterial{};
    bool m_hasBranches = false;
    bool m_hasLeaves = false;
};

#endif // PLANTRENDERER_H
