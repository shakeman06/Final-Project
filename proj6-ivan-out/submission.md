## Project 6: Final Project Gear Up

The project handout can be found [here](https://cs1230.graphics/projects/final/gear-up).

### Test Cases

#### High Dynamic Range (HDR) — 60 Points

All exposure tests use `hdr_gallery.json` with bloom strength set to 0.00 and an unchanged camera position.

| File/Method To Produce Output | Expected Output | Your Output |
| :--- | :--- | :---: |
| **HDR 1: Without Tone Mapping** <br/> Temporarily replace tone mapping with clamping. | Bright regions should become saturated, losing surface shading and detail. | ![HDR Disabled](student_outputs/realtime/required/hdr_disabled.png) |
| **HDR 2: Low Exposure** <br/> Exposure: 0.05 | Details in brightly lit regions should become more visible, while dim regions should become darker. | ![Low Exposure](student_outputs/realtime/required/hdr_low.png) |
| **HDR 3: Medium Exposure** <br/> Exposure: 0.50 | The scene should display a balance between bright and dim regions. | ![Medium Exposure](student_outputs/realtime/required/hdr_medium.png) |
| **HDR 4: High Exposure** <br/> Exposure: 2.00 | Dimly lit regions should become more visible, while brighter regions approach saturation. | ![High Exposure](student_outputs/realtime/required/hdr_high.png) |
| **HDR 5: Framebuffer Verification** <br/> Output RGBA (4.0, 2.0, 1.0, 1.0) in the lighting shader and divide RGB by 4 in the post-processing shader. | Objects should appear orange rather than gray, demonstrating that the framebuffer preserves values above 1.0. | ![HDR Framebuffer Test](student_outputs/realtime/required/hdr_framebuffer.png) |

#### Screen-Space Bloom — 40 Points

The first three tests use `neon_reactor.json` with exposure fixed at 0.25 and an unchanged camera position.

| File/Method To Produce Output | Expected Output | Your Output |
| :--- | :--- | :---: |
| **Bloom 1: Disabled** <br/> Bloom Strength: 0.00 | No glow or light bleeding should appear around bright regions. | ![Bloom Disabled](student_outputs/realtime/required/bloom_disabled.png) |
| **Bloom 2: Moderate Bloom** <br/> Bloom Strength: 0.50 | Bright regions should produce a visible glow extending into neighboring pixels. | ![Moderate Bloom](student_outputs/realtime/required/bloom_medium.png) |
| **Bloom 3: Strong Bloom** <br/> Bloom Strength: 2.00 | The glow around bright regions should become significantly more intense. | ![Strong Bloom](student_outputs/realtime/required/bloom_high.png) |
| **Bloom 4: Below Brightness Threshold** <br/> Input: `bloom_dim_test.json` <br/> Exposure: 2.00 <br/> Bloom Strength: 0.00 | Establishes a baseline for a scene containing only dimly lit objects. | ![Dim Scene Without Bloom](student_outputs/realtime/required/bloom_dim_disabled.png) |
| **Bloom 5: Below Brightness Threshold** <br/> Input: `bloom_dim_test.json` <br/> Exposure: 2.00 <br/> Bloom Strength: 2.00 | The output should remain identical to the previous test, since no fragments exceed the brightness threshold. | ![Dim Scene With Bloom](student_outputs/realtime/required/bloom_dim_enabled.png) |


### Design Choices

The combination of HDR and bloom together was a design choice in itself as the two techniques compliment each other and create a pleasant overlap in terms of post-processing effects. Due to this, a lot of lab 11 code was copied, specifically creating a texture.frag and texture.vert to assist with post-processing.

Beyond just implementing HDR and Bloom, I also implemented sliders to adjust both intensities (in the case of HDR, it is the exposure intensity). This allows the user to see the effect of HDR as the exposure creates the very bright and dark areas HDR converts (when it exceeds the 1.0 range). The bloom effect creates a larger or smaller blur in the post-processing.

Another design choice was to implement brightness extraction and Gaussian blur directly in the post-processing fragment shader rather than creating additional framebuffers and rendering passes. This simplified the implementation while still achieving the desired bloom effect. Bloom is also applied before tone mapping and gamma correction, allowing the additional brightness to be accounted for when converting the HDR image into a displayable range.

### Collaboration/References

AI was used to create JSON files, and assist with formatting this submission document. Beyond that it was used to understand high-level HDR and Bloom concepts as well as general C++ and GLSL syntax.

### Known Bugs

N/A

### Extra Credit

N/A