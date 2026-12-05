#include "lsystemoperation.h"
#include "lsystempreset.h"
#include "lsystemgenerator.h"
#include "turtle.h"
#include "lsystemmesher.h"

#include <iostream>

bool isOperation3D(LSystemOperation op) {
    switch (op) {
    case LSystemOperation::PitchDown:
    case LSystemOperation::PitchUp:
    case LSystemOperation::RollLeft:
    case LSystemOperation::RollRight:
    case LSystemOperation::TurnAround:
        return true;
    default:
        return false;
    }
}

LSystemStateManager::LSystemStateManager()
    : m_preset(nullptr),
    m_angle(25.f),
    m_iterations(0),
    m_stepLength(1.f),
    m_basePosition(0.f, -1.f, 0.f),
    m_height(2.f){
}

void LSystemStateManager::setPreset(const LSystemPreset &preset) {
    m_preset = &preset;
    m_angle = preset.angleDegrees;
    m_iterations = preset.iterations;
    m_stepLength = 1.f;
}

void LSystemStateManager::setAngle(float angleDegrees) {
    if (angleDegrees == m_angle) return;
    m_angle = angleDegrees;
}

void LSystemStateManager::setIterations(int iterations) {
    if (iterations < 0 || iterations == m_iterations) return;
    m_iterations = iterations;
}

void LSystemStateManager::setStepLength(float stepLength) {
    if (stepLength <= 0.f || stepLength == m_stepLength) return;
    m_stepLength = stepLength;
}

void LSystemStateManager::setPlacement(glm::vec3 basePosition, float height) {
    m_basePosition = basePosition;
    m_height = height;
}

bool LSystemStateManager::hasPreset() const {
    return m_preset != nullptr;
}

float LSystemStateManager::getAngle() const {
    return m_angle;
}

int LSystemStateManager::getIterations() const {
    return m_iterations;
}

float LSystemStateManager::getStepLength() const {
    return m_stepLength;
}

const std::vector<RenderShapeData> &LSystemStateManager::getShapes() const { return m_shapes; }

void LSystemStateManager::regenerate() {
    m_shapes.clear();
    if (m_preset == nullptr) return;

    std::vector<std::string> symbols = LSystemGenerator::generate(*m_preset, m_iterations);

    TurtleSettings turtleSettings;
    turtleSettings.angleDegrees = m_angle;
    turtleSettings.stepLength = m_stepLength;
    std::vector<Segment> segments = Turtle::interpret(symbols, *m_preset, turtleSettings);

    m_shapes = LSystemMesher::buildShapes(segments, *m_preset, m_basePosition, m_height);

    std::cout << "L-system \"" << m_preset->name << "\": " << symbols.size() << " symbols, "
              << segments.size() << " branches, " << m_shapes.size() << " objects." << std::endl;
}

bool LSystemStateManager::update() {
    regenerate();
    return true;
}