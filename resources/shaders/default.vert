#version 330 core

// Task 4: declare a vec3 object-space position variable, using
//         the `layout` and `in` keywords.

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

// Task 5: declare `out` variables for the world-space position and normal,
//         to be passed to the fragment shader

out vec3 worldPos;
out vec3 worldNormal;

// Task 6: declare a uniform mat4 to store model matrix

uniform mat4 modelMatrix;

// Task 7: declare uniform mat4's for the view and projection matrix
uniform mat4 projMatrix;
uniform mat4 viewMatrix;

void main() {
    worldPos = vec3(modelMatrix * vec4(position, 1.0));
    worldNormal = normalize(mat3(transpose(inverse(modelMatrix))) * normal);

    gl_Position = projMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);

}
