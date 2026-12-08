#version 330 core

in vec2 uvOut;

uniform sampler2D screenTexture;
uniform float exposure;
uniform float bloomStrength;

out vec4 fragColor;

vec3 calculateBloom() {

    vec2 texelSize = 1.0 / vec2(textureSize(screenTexture, 0));

    vec3 bloom = vec3(0.0);
    float totalWeight = 0.0;

    float threshold = 1.0;
    float sigma = 2.0;

    for (int x = -4; x <= 4; x++) {
        for (int y = -4; y <= 4; y++) {

            vec2 offset = vec2(x, y);

            vec3 sampleColor = texture(
                screenTexture,
                uvOut + offset * texelSize * 2.0
            ).rgb;

            // Gaussian weight
            float weight = exp(
                -dot(offset, offset) / (2.0 * sigma * sigma)
            );

            // Brightness extraction
            float brightness = dot(
                sampleColor,
                vec3(0.2126, 0.7152, 0.0722)
            );

            if (brightness > threshold) {
                bloom += sampleColor * weight;
            }

            totalWeight += weight;
        }
    }

    return bloom / totalWeight;
}

void main() {
    vec3 hdrColor = texture(screenTexture, uvOut).rgb;

    // Bloom
    if (bloomStrength > 0.0) {
        hdrColor += calculateBloom() * bloomStrength;
    }

    // HDR tone mapping
    vec3 mapped = vec3(1.0) - exp(-hdrColor * exposure);

    // Gamma correction
    mapped = pow(max(mapped, vec3(0.0)), vec3(1.0 / 2.2));

    fragColor = vec4(mapped, 1.0);
}