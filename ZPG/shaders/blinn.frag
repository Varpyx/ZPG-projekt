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
in vec3 vertexColor;
out vec4 fragColor;

uniform Light lights[MAX_LIGHTS];
uniform int numberOfLights;

uniform bool useColor; // if true, use vertexColor, else use fragmentColor
uniform vec3 cameraPos;
uniform vec4 ambient; // amb of the scene

uniform vec3 fragmentColor;

// material: ambient, diffuse, specular reflection and shininess
uniform vec3 ra;
uniform vec3 rd;
uniform vec3 rs;
uniform float shininess;

float attenuation(float d, float c, float l, float q)
{
    float att=1.0/ (c + l*d + q*d*d);
    return clamp(att , 0.0 , 1.0);
}

void main(void)
{
    // norm vectors
    vec3 norm = normalize(worldNorm);
    vec3 viewDir = normalize(cameraPos - worldPos);

    vec3 color = useColor ? vertexColor : fragmentColor;

    // ambient
    vec3 result = ra * ambient.rgb * color;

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

        // diffuse
        float diff = max(dot(norm, lightDir), 0.0);
        result += att * diff * rd * lights[i].diffuse.rgb * color;

        // spec
        //hlafway vector
        vec3 halfwayDir = normalize(lightDir + viewDir);
        float spec = pow(max(dot(norm, halfwayDir), 0.0), shininess);

        // light source on the wrong side?
        if (dot(norm, lightDir) < 0.0) {
            spec = 0.0;
        }

        result += att * spec * rs * lights[i].specular.rgb; 
    }

    //I = Ia + Id + Is
    fragColor = vec4(result, 1.0);
}