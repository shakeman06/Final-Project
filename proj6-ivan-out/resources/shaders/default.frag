#version 330 core
struct Light {
    int type;
    vec4 pos;
    vec4 dir;
    vec4 color;
    vec3 function;
    float angle;
    float penumbra;
};

uniform Light lights[8];
uniform int numLights;

in vec3 wsp;
in vec3 wsn;

out vec4 fragColor;

uniform float m_ka;
uniform float m_kd;
uniform float m_ks;

uniform float m_shininess;
uniform vec3 m_cameraPos;

uniform vec4 m_ambient;
uniform vec4 m_diffuse;
uniform vec4 m_specular;

const float PI = 3.14159265;

void main() {

    float ambientIrradiance = 1.0;

    fragColor = vec4(
        ambientIrradiance * m_ka * m_ambient.rgb / PI,
        1.0
    );

    for (int i = 0; i < numLights; i++) {
        Light light = lights[i];

        vec3 normal = normalize(wsn);
        vec3 directionToCamera = normalize(m_cameraPos - wsp);

        float intensity = 40.0;

        float red = light.color[0] * intensity;
        float green = light.color[1] * intensity;
        float blue = light.color[2] * intensity;

        float att = 1;

        vec3 w;

        if(light.type != 1){
            float d = length(wsp - vec3(light.pos));

            att = 1.0 / max(d * d, 0.0001);
        }

        switch(light.type){
            case 0:{
                vec3 lpos = vec3(light.pos);
                vec3 sdir = normalize(lpos - wsp);

                w = -sdir;
                break;
            }
            case 1:{
                vec3 sdir = -normalize(vec3(light.dir));

                w = -sdir;
                break;
            }
            case 2:{
                vec3 lpos = vec3(light.pos);
                vec3 sdir = normalize(lpos - wsp);
                vec3 spotDir = normalize(vec3(light.dir));

                float theta = acos(clamp(dot(spotDir, -sdir), -1.0, 1.0));

                if (theta <= light.angle) {
                    w = -sdir;

                    float outer = light.angle;
                    float inner = outer - light.penumbra;

                    if (inner < theta && theta <= outer) {
                        float frac = (theta - inner) / (outer - inner);
                        float falloff = -2.f * frac * frac * frac + 3.f * frac * frac;

                        red *= (1 - falloff);
                        green *= (1 - falloff);
                        blue *= (1 - falloff);
                    }
                }
                else {
                    continue;
                }
                break;
            }
        }

        float nl = -dot(normal, w);
        if (nl < 0){
            nl = 0;
        }

        float dr = m_kd * att * red * (m_diffuse[0] * nl) / PI;
        float dg = m_kd * att * green * (m_diffuse[1] * nl) / PI;
        float db = m_kd * att * blue * (m_diffuse[2] * nl) / PI;

        fragColor.r += dr;
        fragColor.g += dg;
        fragColor.b += db;

        if (nl > 0.0 && m_shininess > 0.0) {
            vec3 r = w - 2.f * dot(w, normal) * normal;
            float rv = clamp(dot(r, directionToCamera), 0.f, 1.f);

            float specNorm = (m_shininess + 2.0) / (2.0 * PI);

            fragColor.r += att * red * m_ks * m_specular[0]
                         * pow(rv, m_shininess) * specNorm * nl;

            fragColor.g += att * green * m_ks * m_specular[1]
                         * pow(rv, m_shininess) * specNorm * nl;

            fragColor.b += att * blue * m_ks * m_specular[2]
                         * pow(rv, m_shininess) * specNorm * nl;
        }
    }
}