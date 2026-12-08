#version 330 core

in vec2 fragUV;
uniform sampler2D myTexture;
out vec4 fragColor;

void main() {
    vec4 color = texture(myTexture, fragUV);
    fragColor = vec4(vec3(1.0) - color.rgb, color.a);
}
