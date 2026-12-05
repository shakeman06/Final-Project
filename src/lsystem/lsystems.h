#ifndef LSYSTEMS_H
#define LSYSTEMS_H

#include "lsystempreset.h"

// The L-systems available to the scene. Code picks one of these for each object.
enum class LSystemType {
    FanCoral,
    Tree
};

// This class defines the built-in L-systems. Each is built once, the first time it is requested,
// and stays alive for the whole program (so LSystemStateManager can keep a reference to it).
class LSystems {
public:
    // The preset for the given L-system type.
    static const LSystemPreset &get(LSystemType type);
    static bool fromName(const std::string &name, LSystemType &out);

private:
    // Flat, fan-shaped sea coral (gorgonian): a short stalk that forks into two over and over,
    // filling a half-circle in one plane. 2D, so it faces the camera.
    static LSystemPreset buildFanCoral();

    // 3D tree: a trunk that splits into three branches at every node, each pitched outward
    // and rolled to a different side, so it looks full from every direction.
    static LSystemPreset buildTree();
};

#endif // LSYSTEMS_H
