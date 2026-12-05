#include "lsystems.h"

#include "lsystems.h"

#include <iostream>

const LSystemPreset &LSystems::get(LSystemType type) {
    // built once, on first use
    static const LSystemPreset fanCoral = buildFanCoral();
    static const LSystemPreset tree = buildTree();

    switch (type) {
    case LSystemType::FanCoral: return fanCoral;
    case LSystemType::Tree:     return tree;
    }
    return tree;   // unreachable; keeps the compiler happy
}

/**
 * Fan coral: X -> F[+X][-X]
 * Every growing tip adds one segment, then forks into two tips (one turned left, one turned right).
 * After 9 rewrites there are 2^9 = 512 tips, spread in a half-circle in one plane.
 */
LSystemPreset LSystems::buildFanCoral() {
    LSystemPreset preset;
    preset.name = "Fan coral";
    preset.is3D = false;
    preset.alphabet = LSystemPreset::standardAlphabet(preset.is3D);

    preset.initiator = LSystemPreset::toSymbols("FFX");          // short stalk, then the growing tip
    preset.rules["X"] = LSystemPreset::toSymbols("F[+X][-X]");

    preset.angleDegrees = 15.f;   // small fork angle keeps the fan dense and mostly upright
    preset.iterations = 9;

    // coral orange, no leaves, thin branches
    preset.branchMaterial = LSystemPreset::makeMaterial({0.25f, 0.08f, 0.05f}, {0.9f, 0.38f, 0.22f},
                                                        {0.3f, 0.3f, 0.3f}, 20.f);
    preset.hasLeaves = false;
    preset.trunkRadius = 0.012f;

    std::string error;
    if (!preset.isValid(error)) std::cerr << "Invalid L-system preset: " << error << std::endl;
    return preset;
}

/**
 * Tree: X -> F[&X]/////[&X]///////[&X]
 * Every growing tip adds one segment, then splits into three branches, each pitched outward (&).
 * Between branches the turtle rolls (/) 5 and 7 steps (125 and 175 degrees), so the branches
 * point in different directions and the tree is full from every side.
 */
LSystemPreset LSystems::buildTree() {
    LSystemPreset preset;
    preset.name = "Tree";
    preset.is3D = true;
    preset.alphabet = LSystemPreset::standardAlphabet(preset.is3D);

    preset.initiator = LSystemPreset::toSymbols("FFX");          // trunk, then the growing tip
    preset.rules["X"] = LSystemPreset::toSymbols("F[&X]/////[&X]///////[&X]");

    preset.angleDegrees = 25.f;
    preset.iterations = 6;

    // brown bark, green leaves at the branch tips
    preset.branchMaterial = LSystemPreset::makeMaterial({0.15f, 0.08f, 0.03f}, {0.45f, 0.28f, 0.12f},
                                                        {0.1f, 0.1f, 0.1f}, 5.f);
    preset.leafMaterial = LSystemPreset::makeMaterial({0.05f, 0.15f, 0.05f}, {0.25f, 0.65f, 0.2f},
                                                      {0.2f, 0.3f, 0.2f}, 15.f);
    preset.hasLeaves = true;

    std::string error;
    if (!preset.isValid(error)) std::cerr << "Invalid L-system preset: " << error << std::endl;
    return preset;
}

// generated with Claude (start)
bool LSystems::fromName(const std::string &name, LSystemType &out) {
    if (name == "fanCoral") { out = LSystemType::FanCoral; return true; }
    if (name == "tree")     { out = LSystemType::Tree;     return true; }
    return false;
}
// generated with Claude (end)