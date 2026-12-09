# Final-Project

# Settings

## Shape and camera

| Setting | Range | What it does |
|---|---|---|
| Shape Parameter 1 | 1 to 25 | Smoothness of the built-in shapes (higher is smoother and heavier, no effect on OBJ meshes). |
| Shape Parameter 2 | 1 to 25 | Second smoothness value, controls the slices around the sphere, cone and cylinder. |
| Near Plane | 0.01 to 10 | Closest distance the camera sees, anything nearer is clipped. |
| Far Plane | 10 to 100 | Farthest distance the camera sees, anything farther is clipped. |

## Depth Shading

| Setting | Range | What it does |
|---|---|---|
| Strength | 0 to 1 | How dark far parts get (0 is off, 1 fades them to black). |
| Start Distance | 0 to 20 | Distance from the camera where dimming begins. |
| End Distance | 0 to 20 | Distance where dimming reaches full strength. |

## Post-processing

| Setting | Range | What it does |
|---|---|---|
| Bloom | on or off | Adds a glow around bright areas. |
| Bloom Threshold | 0 to 10 | How bright a pixel must be to glow (lower means more glow). |
| Bloom Intensity | 0 to 3 | How strongly the glow is added back to the image. |
| Tone Mapping | on or off | Compresses HDR brightness into the displayable range and applies gamma. |
| Exposure | 0.01 to 4 | Brightness before tone mapping (higher is brighter). |

## ASCII

| Setting | Range | What it does |
|---|---|---|
| ASCII | on or off | Turns the text-character filter on. |
| ASCII Cell Size | 4 to 32 | Pixels per character (smaller means more detail). |
| ASCII Color | on or off | Tints each character with its cell color, or draws white only. |
| ASCII Contrast | 0.2 to 1.5 | Brightness curve before picking a character (lower is brighter and denser). |
| ASCII Max Glyph | 1 to 9 | Highest character in the 10 glyph set the filter may use (9 is the densest). |

## Only in settings.h

| Setting | Range | What it does |
|---|---|---|
| `density` | any, keep `density * 60 * life` at 5000 or less | New spore particles spawned per frame. |
| `life` | any, seconds | How long each particle lives. |
| `iterations` | 1 to 8 | How many times the L-system rewrites itself (higher is bigger and denser plants). |

## References
- [Video reference](https://www.youtube.com/watch?v=gg40RWiaHRY)
- [LearnOpenGL: Instancing](https://learnopengl.com/Advanced-OpenGL/Instancing)
- [LearnOpenGL: Bloom](https://learnopengl.com/Advanced-Lighting/Bloom)
- [Tiger model by Sloyd](https://www.sloyd.ai/free-3d-models/model/a-ferocious-tiger-figurine-with-a-muscular-body-inzht46x), licensed [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
- [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader)
