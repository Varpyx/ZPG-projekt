#version 330 core

#define MAX_LIGHTS 10

struct Light {
    vec4 position;
    vec4 diffuse;
    vec4 specular;
    vec4 direction;
    vec3 att;
    int type;
    float cutOff; // cos of the cone half-angle (spotlight only)
};

in vec3 worldPos;
in vec3 worldNorm;
out vec4 fragColor;

uniform Light lights[MAX_LIGHTS];
uniform int numberOfLights;

uniform vec4 ambient;
uniform vec3 fragmentColor;

// material: ambient and diffuse reflection (Lambert has no specular part)
uniform vec3 ra;
uniform vec3 rd;

float attenuation(float d, float c, float l, float q)
{
    return clamp(1.0 / (c + l * d + q * d * d), 0.0, 1.0);
}

void main(void)
{
    vec3 norm = normalize(worldNorm);
    vec3 result = ra * ambient.rgb;
    
    //Ia + sum(Id)
    for(int i = 0; i < numberOfLights; i++) {
        vec3 lightDir;
        float att;

        // directional light - no attenuation
        if(lights[i].type == 0) {
            lightDir = normalize(-lights[i].direction.xyz);
            att = 1.0;
        } else {
            float dist = length(lights[i].position.xyz - worldPos);
            //direction of light
            lightDir = normalize(lights[i].position.xyz - worldPos);

            att = attenuation(dist, lights[i].att.x, lights[i].att.y, lights[i].att.z);
        
            //flashlight or reflector
            if (lights[i].type == 2){
                float alpha = lights[i].cutOff;
                float dotLF = dot(lightDir, normalize(-lights[i].direction.xyz));
            
                float intensity = clamp((dotLF - alpha) / (1.0 - alpha), 0.0, 1.0);
                att *= intensity;
            }
        }
        float diff = max(dot(lightDir, norm), 0.0);
        result += att * diff * rd * lights[i].diffuse.rgb;
        
    }

    fragColor = vec4(result * fragmentColor, 1.0);
}