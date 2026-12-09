#version 330 core

in vec2 fragUV;

uniform vec2 screenSize;
uniform vec2 cellSize;
uniform sampler2D myTexture;
uniform sampler2D asciiAtlas;
uniform sampler2D edgeAtlas;
uniform bool monochrome;

out vec4 fragColor;

const float EDGE_THRESHOLD = 0.3;
const float PI = 3.14159265;

// Luminance of the cell at (cell + offset), sampled at its center
float cellLum(vec2 cell, vec2 offset)
{
    vec2 uv = (cell + offset + 0.5) * cellSize / screenSize;
    uv = clamp(uv, vec2(0.0), vec2(1.0));
    vec3 c = texture(myTexture, uv).rgb;
    return max(dot(c, vec3(0.299, 0.587, 0.114)), 0.0);
}

void main()
{
    // UV snapping for pixelation
    vec2 p = fragUV * screenSize;
    vec2 cell = floor(p / cellSize);
    vec2 uvSnapped = (cell + 0.5) * cellSize / screenSize;
    vec2 localPixel = mod(p, cellSize);

    vec3 cellColor = texture(myTexture, uvSnapped).rgb;
    vec3 tint = monochrome ? vec3(1.0) : cellColor;

    // 3x3 neighborhood of cell luminances
    float tl = cellLum(cell, vec2(-1.0,  1.0));
    float t  = cellLum(cell, vec2( 0.0,  1.0));
    float tr = cellLum(cell, vec2( 1.0,  1.0));
    float l  = cellLum(cell, vec2(-1.0,  0.0));
    float L  = cellLum(cell, vec2( 0.0,  0.0));
    float r  = cellLum(cell, vec2( 1.0,  0.0));
    float bl = cellLum(cell, vec2(-1.0, -1.0));
    float b  = cellLum(cell, vec2( 0.0, -1.0));
    float br = cellLum(cell, vec2( 1.0, -1.0));

    // Sobel
    float gx = (tr + 2.0 * r + br) - (tl + 2.0 * l + bl);
    float gy = (tl + 2.0 * t + tr) - (bl + 2.0 * b + br);
    float mag = sqrt(gx * gx + gy * gy);

    if (mag > EDGE_THRESHOLD) {
        // Gradient angle folded into [0, pi)
        float theta = atan(gy, gx);
        if (theta < 0.0) theta += PI;

        // 0 = |, 1 = -, 2 = /, 3 = \  (gradient is perpendicular to the edge)
        float edgeIndex;
        if (theta < PI / 8.0 || theta >= 7.0 * PI / 8.0) edgeIndex = 0.0;
        else if (theta < 3.0 * PI / 8.0)                 edgeIndex = 3.0;
        else if (theta < 5.0 * PI / 8.0)                 edgeIndex = 1.0;
        else                                             edgeIndex = 2.0;

        vec2 edgeUV = vec2((edgeIndex + localPixel.x / cellSize.x) / 4.0,
                           localPixel.y / cellSize.y);
        float edge_char = texture(edgeAtlas, edgeUV).r;
        fragColor = vec4(edge_char * tint, 1.0);
        return;
    }

    // Normal luminance glyph
    float char_index = min(floor(L * 10.0), 9.0);
    vec2 atlasUV = vec2((char_index + localPixel.x / cellSize.x) / 10.0,
                        localPixel.y / cellSize.y);
    float ascii_char = texture(asciiAtlas, atlasUV).r;
    fragColor = vec4(ascii_char * tint, 1.0);
}