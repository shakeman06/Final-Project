#version 330 core

in vec2 fragUV;

uniform sampler2D myTexture;

out vec4 fragColor;

const float PI = 3.14159265;
const float GRADIENT_THRESHOLD = 0.5;

float maskAt(vec2 offset, vec2 texel) {
    return texture(myTexture, fragUV + offset * texel).a;
}

void main()
{
    vec2 texel = 1.0 / vec2(textureSize(myTexture, 0));
    vec4 original = texture(myTexture, fragUV);

    // 3x3 neighborhood of the edge mask (+y is up in UV space)
    float tl = maskAt(vec2(-1.0,  1.0), texel);
    float tc = maskAt(vec2( 0.0,  1.0), texel);
    float tr = maskAt(vec2( 1.0,  1.0), texel);
    float ml = maskAt(vec2(-1.0,  0.0), texel);
    float mr = maskAt(vec2( 1.0,  0.0), texel);
    float bl = maskAt(vec2(-1.0, -1.0), texel);
    float bc = maskAt(vec2( 0.0, -1.0), texel);
    float br = maskAt(vec2( 1.0, -1.0), texel);

    float Gx = (tr + 2.0 * mr + br) - (tl + 2.0 * ml + bl);
    float Gy = (tl + 2.0 * tc + tr) - (bl + 2.0 * bc + br);

    float alpha = 0.0;
    if (length(vec2(Gx, Gy)) > GRADIENT_THRESHOLD) {
        float theta = atan(Gy, Gx);
        if (theta < 0.0) {
            theta += PI;
        }

        // Bucket the gradient angle (centers 0, pi/4, pi/2, 3pi/4).
        // The edge is perpendicular to the gradient.
        int idx;
        if (theta < PI / 8.0 || theta >= 7.0 * PI / 8.0) {
            idx = 0; // gradient ~0: vertical edge "|"
        } else if (theta < 3.0 * PI / 8.0) {
            idx = 3; // gradient ~pi/4: edge runs up-left "\"
        } else if (theta < 5.0 * PI / 8.0) {
            idx = 1; // gradient ~pi/2: horizontal edge "-"
        } else {
            idx = 2; // gradient ~3pi/4: edge runs up-right "/"
        }

        alpha = float(idx + 1) * 0.25;
    }

    fragColor = vec4(original.rgb, alpha);
}
