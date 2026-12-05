#ifndef LSYSTEMOPERATION_H
#define LSYSTEMOPERATION_H

#include "utils/scenedata.h"
#include <glm/glm.hpp>
#include <vector>

// What the turtle does when it reads a symbol.
// Presets map their own symbols to one of these, so the turtle never hard-codes characters.
enum class LSystemOperation {
    ForwardDraw, // Move forward and draw a line.
    ForwardNoDraw, // Move forward without drawing a line.
    LeftRotate, // Turn left
    RightRotate, // Turn right
    Push, // Start a branch, i.e. push turtle position onto a stack
    Pop, // Complete a branch, i.e. pop turtle position from a stack
    X, // Do nothing
    TurnLeft, // Turn left in 3D space (yaw)
    TurnRight, // Turn right in 3D space (yaw)
    PitchUp, // Pitch up in 3D space
    PitchDown, // Pitch down in 3D space
    RollLeft, // Roll left in 3D space
    RollRight, // Roll right in 3D space
    TurnAround, // Turn around in 3D space
    None
};

// True for operations that only make sense in 3D (pitch, roll, turn around).
bool isOperation3D(LSystemOperation op);

struct LSystemPreset;   // defined in lsystempreset.h

// This class holds the L-system currently in use: which preset, its parameters, and the
// generated plant. It only regenerates when something has changed (the dirty flag).
class LSystemStateManager {
public:
    LSystemStateManager();

    // Choose which L-system to grow. Resets angle, iterations and step length to the preset's defaults.
    // The preset must stay alive while it is in use (presets from LSystems::get() always do).
    void setPreset(const LSystemPreset &preset);

    // Override the preset's defaults. Each marks the state dirty only if the value changes.
    void setAngle(float angleDegrees);
    void setIterations(int iterations);
    void setStepLength(float stepLength);

    // Where the plant stands (bottom-center) and how tall it is, in world units.
    void setPlacement(glm::vec3 basePosition, float height);

    // Regenerates the plant if anything changed since last time. Returns true if it regenerated.
    bool update();

    // Getters
    bool hasPreset() const;
    float getAngle() const;
    int getIterations() const;
    float getStepLength() const;
    const std::vector<RenderShapeData> &getShapes() const;

private:
    void regenerate();

    const LSystemPreset *m_preset;
    float m_angle;
    int m_iterations;
    float m_stepLength;

    glm::vec3 m_basePosition;
    float m_height;

    std::vector<RenderShapeData> m_shapes;
};

#endif // LSYSTEMOPERATION_H
