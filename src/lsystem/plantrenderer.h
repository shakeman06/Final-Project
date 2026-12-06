#ifndef PLANTRENDERER_H
#define PLANTRENDERER_H

#include "gl/meshrenderer.h"
#include "utils/sceneparser.h"
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

/**
 * @brief store l system types and VBO/VAO so are only called once per type, like shapes in Proj 5
 */
class PlantRenderer {
public:
    void initialize();
    void paint(GLuint shader) const;
    void finish();
    void bake(const std::vector<RenderShapeData> &shapes, const glm::mat4 &objCtm);

private:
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
