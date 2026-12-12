#version 330 core
// Owner: Member 3
// Phong with one directional, NR_POINT_LIGHTS point and one spot light, built
// from reference/lab5/6_multiple_lights.cpp. One function per light type, all
// results added, exactly as the lab does it.
//
// NR_POINT_LIGHTS must stay equal to LightManager::MAX_POINT_LIGHTS.

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

struct Material {
    sampler2D diffuse;    // texture unit 0, named texture_diffuse1 by Model
    sampler2D specular;   // texture unit 1
    float     shininess;
};

struct DirLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3  position;
    vec3  ambient;
    vec3  diffuse;
    vec3  specular;
    float constant;
    float linear;
    float quadratic;
};

struct SpotLight {
    vec3  position;
    vec3  direction;
    vec3  ambient;
    vec3  diffuse;
    vec3  specular;
    float constant;
    float linear;
    float quadratic;
    float cutOff;
    float outerCutOff;
};

#define NR_POINT_LIGHTS 4

uniform vec3       viewPos;
uniform Material   material;
uniform DirLight   dirLight;
uniform PointLight pointLights[NR_POINT_LIGHTS];
uniform SpotLight  spotLight;
uniform SpotLight  ceilingSpot;   // a fixed spot light (black where a room has none)

// Member 4's colour-change animation and the damage-free tinting of objects
// go through this. 1,1,1 leaves the texture untouched.
uniform vec3 objectTint;   // set every draw by Application; 1,1,1 = texture unchanged
uniform vec3 emissive;     // above 0 = self-lit (bulb, flames, TV screen), 0 = lit normally

vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir, vec3 tex, vec3 spec)
{
    vec3 lightDir   = normalize(-light.direction);
    float diff      = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float sp        = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

    return light.ambient * tex + light.diffuse * diff * tex + light.specular * sp * spec;
}

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 tex, vec3 spec)
{
    vec3 lightDir   = normalize(light.position - fragPos);
    float diff      = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float sp        = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

    float d           = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * d + light.quadratic * d * d);

    vec3 ambient  = light.ambient  * tex;
    vec3 diffuse  = light.diffuse  * diff * tex;
    vec3 specular = light.specular * sp   * spec;
    return (ambient + diffuse + specular) * attenuation;
}

vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 tex, vec3 spec)
{
    vec3 lightDir   = normalize(light.position - fragPos);
    float diff      = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float sp        = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

    float d           = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * d + light.quadratic * d * d);

    // Soft cone edge between the inner and outer cut-off.
    float theta     = dot(lightDir, normalize(-light.direction));
    float epsilon   = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);

    vec3 ambient  = light.ambient  * tex;
    vec3 diffuse  = light.diffuse  * diff * tex;
    vec3 specular = light.specular * sp   * spec;
    return (ambient + diffuse * intensity + specular * intensity) * attenuation;
}

void main()
{
    vec3 norm    = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);

    vec3 tex  = vec3(texture(material.diffuse,  TexCoords)) * objectTint;
    vec3 spec = vec3(texture(material.specular, TexCoords));

    vec3 result = CalcDirLight(dirLight, norm, viewDir, tex, spec);
    for (int i = 0; i < NR_POINT_LIGHTS; i++)
        result += CalcPointLight(pointLights[i], norm, FragPos, viewDir, tex, spec);
    result += CalcSpotLight(spotLight, norm, FragPos, viewDir, tex, spec);
    result += CalcSpotLight(ceilingSpot, norm, FragPos, viewDir, tex, spec);

    if (emissive.r > 0.0) {
        // Self-lit surfaces show their own colour, like the lab 5 light cube.
        // Not from the labs: discard cuts the flame shapes out of their quads.
        if (texture(material.diffuse, TexCoords).a < 0.5)
            discard;
        result = tex * emissive;
    }
    FragColor = vec4(result, 1.0);
}
