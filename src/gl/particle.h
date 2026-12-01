#ifndef PARTICLE_H
#define PARTICLE_H

#include <glm/glm.hpp>
#include <vector>
#include <GL/glew.h>

struct Particle {
    glm::vec2 position, velocity;
    glm::vec4 color;
    float life;

    Particle()
        : position(0.0f), velocity(0.0f), color(1.0f), life(0.0f) { }
};

class ParticleGenerator {
public:
    void initialize(unsigned int maxParticles);
    void update(float dt, int newParticles, float lifespan, glm::vec3 emitterPos);
    void paint(GLuint shader) const;
    void finish();

private:
    unsigned int firstUnusedParticle();
    void respawnParticle(Particle &p, float life, glm::vec3 emitPos);

    std::vector<Particle> m_particles;
    unsigned int lastUsed = 0;
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
};

#endif // PARTICLE_H
