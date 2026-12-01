#include "particle.h"

#include <cstdlib>


// generated with Claude (start)
static float randRange(float min, float max) {
    return min + (max - min) * (rand() / (float)RAND_MAX);
}
// generated with Claude (end)

void ParticleGenerator::initialize(unsigned int maxParticles) {
    m_particles.assign(maxParticles, Particle());   // all start dead (life = 0)

    // one quad = 2 triangles, corners from -0.5 to 0.5 (counter-clockwise)
    float quad[] = {
        -0.5f, -0.5f,   0.5f, -0.5f,   0.5f,  0.5f,
        -0.5f, -0.5f,   0.5f,  0.5f,  -0.5f,  0.5f
    };

    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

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

void ParticleGenerator::paint(GLuint shader) const {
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
    //float random = ((rand() % 100) - 50) / 10.0f;

    glm::vec3 dir(randRange(-1.f, 1.f), randRange(-1.f, 1.f), randRange(-1.f, 1.f));
    float rColor = 0.5f + ((rand() % 100) / 100.0f);

    if (glm::length(dir) < 0.001f) dir = glm::vec3(0.f, 1.f, 0.f);   // avoid normalizing zero

    p.position = emitPos + glm::normalize(dir) * 0.55f;            // sphere radius 0.5
    p.color = glm::vec4(rColor, rColor, rColor, 1.0f);
    p.life = 1.0f;

    // generated with Claude (start)
    p.velocity = glm::vec3(randRange(-0.2f, 0.2f),    // slight sideways drift
                           randRange( 0.5f, 1.0f),    // gentle upward start
                           randRange(-0.2f, 0.2f));
    // generated with Claude (end)
}