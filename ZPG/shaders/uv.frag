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

in vec2 vUV;
in vec3 worldPos;
in vec3 worldNorm;
out vec4 fragColor;

uniform Light lights[MAX_LIGHTS];
uniform int numberOfLights;

uniform vec3 cameraPos;
uniform vec4 ambient; // amb of the scene

uniform vec3 fragmentColor;

// material: ambient, diffuse, specular reflection and shininess
uniform vec3 ra;
uniform vec3 rd;
uniform vec3 rs;
uniform float shininess;
uniform sampler2D textureUnitID;

float attenuation(float d, float c, float l, float q)
{
    // d = distance from the light to the fragment
    // c = constant attenuation factor
    // l = linear attenuation factor
    // q = quadratic attenuation factor
    float att=1.0/ (c + l*d + q*d*d);
    return clamp(att , 0.0 , 1.0);
}

void main(void)
{
    //get color from texture
    vec3 textColor = texture(textureUnitID, vUV).xyz;
    // norm vectors
    vec3 norm = normalize(worldNorm);
    vec3 viewDir = normalize(cameraPos - worldPos);

    // ambient
    vec3 result = ra * ambient.rgb * textColor;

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
        result += att * diff * rd * lights[i].diffuse.rgb * textColor;

        // spec
        vec3 reflectDir = reflect(-lightDir, norm);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);

        // light source on the wrong side?
        if (dot(norm, lightDir) < 0.0) {
            spec = 0.0;
        }

        result += att * spec * rs * lights[i].specular.rgb; 
    }

    //I = Ia + Id + Is
    fragColor = vec4(result, 1.0);
}

