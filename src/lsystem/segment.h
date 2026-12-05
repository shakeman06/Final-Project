#ifndef SEGMENT_H
#define SEGMENT_H

#include <glm/glm.hpp>

struct Segment {
    glm::vec3 start;
    glm::vec3 end;
    float radius;
    int depth;
};

#endif // SEGMENT_H
