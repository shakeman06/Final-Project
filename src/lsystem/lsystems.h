#ifndef LSYSTEMS_H
#define LSYSTEMS_H

#include "lsystempreset.h"

// The L-systems available to the scene. Code picks one of these for each object.
enum class LSystemType {
    FanCoral,
    Tree
};

/**
 * @brief handles building l systems in 3D
 */
class LSystems {
public:
    static float randRange(float min, float max);
    // get which preset plant in scene is
    static const LSystemPreset &get(LSystemType type);
    static bool fromName(const std::string &name, LSystemType &out);

private:
    static LSystemPreset buildFanCoral();
    static LSystemPreset buildTree();
    static LSystemPreset buildSporeTree();
};

#endif // LSYSTEMS_H
