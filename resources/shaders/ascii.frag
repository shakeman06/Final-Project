#version 330 core

in vec2 fragUV;

uniform vec2 screenSize;
uniform vec2 cellSize;
uniform sampler2D myTexture;
uniform sampler2D asciiAtlas;
uniform bool useColor;

out vec4 fragColor;

void main()
{
    // UV snapping for pixelation
    vec2 p = fragUV * screenSize;
    vec2 cell = floor(p/cellSize);
    vec2 uvSnapped = (cell+0.5) * cellSize / screenSize;

    // Calculate cell luminance
    vec3 cellColor = texture(myTexture, uvSnapped).rgb;
    float luminance = clamp(dot(cellColor, vec3(0.299, 0.587, 0.114)), 0.0, 1.0);

    // Find ASCII char coordinates
    float char_index  = min(floor(luminance * 10.0), 9.0);
    vec2 localPixel = mod(p, cellSize);
    vec2 atlasUV = vec2((char_index + localPixel.x / cellSize.x) / 10.0,
                        localPixel.y / cellSize.y);

    // Sample and color ASCII char
    float ascii_char = texture(asciiAtlas, atlasUV).r;
    fragColor = vec4(ascii_char * (useColor ? cellColor : vec3(1.0)), 1.0);
}