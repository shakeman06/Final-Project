#version 330 core

in vec2 fragUV;

uniform sampler2D myTexture;

out vec4 fragColor;

const float SIGMA = 1.0;
const float K = 1.6;
const int R = 4;
const float EDGE_THRESHOLD = 0.1;

float luminance(vec3 c) {
    return dot(c, vec3(0.299, 0.587, 0.114));
}

void main()
{
    vec2 texel = 1.0 / vec2(textureSize(myTexture, 0));
    vec4 original = texture(myTexture, fragUV);

    float s1 = SIGMA;
    float s2 = SIGMA * K;
    float sum1 = 0.0;
    float sum2 = 0.0;
    float weightSum1 = 0.0;
    float weightSum2 = 0.0;

    for (int y = -R; y <= R; y++) {
        for (int x = -R; x <= R; x++) {
            float L = luminance(texture(myTexture, fragUV + vec2(float(x), float(y)) * texel).rgb);
            float d2 = float(x * x + y * y);
            float w1 = exp(-d2 / (2.0 * s1 * s1));
            float w2 = exp(-d2 / (2.0 * s2 * s2));
            sum1 += w1 * L;
            sum2 += w2 * L;
            weightSum1 += w1;
            weightSum2 += w2;
        }
    }

    float D = sum1 / weightSum1 - sum2 / weightSum2;
    float mask = D > EDGE_THRESHOLD ? 1.0 : 0.0;

    fragColor = vec4(original.rgb, mask);
}
