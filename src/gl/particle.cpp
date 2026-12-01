#include "particle.h"

#include <cstdlib>


// generated with Claude (start)
static float randRange(float min, float max) {
    return min + (max - min) * (rand() / (float)RAND_MAX);
}
// generated with Claude (end)

void ParticleGenerator::initialize(unsigned int maxParticles) {
    unsigned int nr_particles = 500;
    std::vector<Particle> particles;

    for (unsigned int i = 0; i < nr_particles; ++i)
        particles.push_back(Particle());
}

void ParticleGenerator::update(float dt, int newParticles, float life, glm::vec3 emitPos) {
    // add new particles
    for (int i = 0; i < newParticles; i++) {
        unsigned int unusedParticle = firstUnusedParticle();
        respawnParticle(m_particles[unusedParticle], life, emitPos);
    }

    // update all particles
    for (unsigned int i = 0; i < m_particles.size(); ++i)
    {
        Particle &p = m_particles[i];
        p.life -= dt; // reduce life
        if (p.life > 0.0f)
        {	// particle is alive, thus update
            p.position -= p.velocity * dt;
            p.color.a -= dt * 2.5f;
        }
    }
}

void ParticleGenerator::draw(GLuint shader) const {
    glUseProgram(shader);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    GLint offsetLoc = glGetUniformLocation(shader, "offset");
    GLint colorLoc  = glGetUniformLocation(shader, "color");
    glUniform1f(glGetUniformLocation(shader, "size"), 0.08f);

    glBindVertexArray(m_vao);

    for (Particle p : m_particles)
    {
        if (p.life > 0.0f)
        {
            glUniform3fv(offsetLoc, 1, &p.position[0]);
            glUniform4fv(colorLoc,  1, &p.color[0]);
            glDrawArrays(GL_TRIANGLES, 0, 6);
        }
    }

    glBindVertexArray(0);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void ParticleGenerator::finish() {
    glDeleteBuffers(1, &m_vbo);
    glDeleteVertexArrays(1, &m_vao);
    m_vbo = 0;
    m_vao = 0;
}

// Finds the index of a dead particle, starting from the last one used.
// If every particle is alive, overwrites particle 0.
unsigned int ParticleGenerator::firstUnusedParticle() {
    // search from last used particle, this will usually return almost instantly
    for (unsigned int i = lastUsed; i < m_particles.size(); i++) {
        if (m_particles[i].life <= 0.f) {
            lastUsed = i;
            return i;
        }
    }

    // otherwise, do a linear search
    for (unsigned int i = 0; i < lastUsed; i++) {
        if (m_particles[i].life <= 0.f) {
            lastUsed = i;
            return i;
        }
    }

    // override first particle if all others are alive
    lastUsed = 0;
    return 0;
}

// Places a particle on the emitter sphere's surface with a fresh color, lifespan and velocity.
void ParticleGenerator::respawnParticle(Particle &p, float life, glm::vec3 emitPos) {
    float random = ((rand() % 100) - 50) / 10.0f;
    float rColor = 0.5f + ((rand() % 100) / 100.0f);
    p.position = emitPos + random;
    p.color = glm::vec4(rColor, rColor, rColor, 1.0f);
    p.life = 1.0f;

    // generated with Claude (start)
    p.velocity = glm::vec3(randRange(-0.2f, 0.2f),    // slight sideways drift
                           randRange( 0.5f, 1.0f),    // gentle upward start
                           randRange(-0.2f, 0.2f));
    // generated with Claude (end)
}