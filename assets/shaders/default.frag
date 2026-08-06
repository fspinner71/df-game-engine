#version 330

in vec2 uv;
in vec3 norm;
in vec3 pos;

out vec4 frag_color;

uniform sampler2D diffuse;
uniform sampler2D normal;
uniform sampler2D roughness;
uniform sampler2D metallic;

uniform int num_point_lights;
uniform int num_dir_lights;
uniform int num_spot_lights;

#define max_point_light 16
#define max_dir_light 16
#define max_spot_light 16

struct point_light {
    vec3 color;
    float brightness;

    float constant;
    float linear;
    float quadratic;

    vec3 position;
};

struct dir_light {
    vec3 color;
    float brightness;

    vec3 direction;
};

struct spot_light {
    vec3 color;
    float brightness;

    float inner_cutoff;
    float outer_cutoff;

    vec3 position;
    vec3 direction;
};

uniform point_light point_lights[max_point_light];
uniform dir_light dir_lights[max_dir_light];
uniform spot_light spot_lights[max_spot_light];

vec3 calculate_point_light(point_light light, vec3 p, vec3 n) {
    float dist = length(light.position - p);
    float diff = max(dot(normalize(n), normalize(light.position - p)), 0.f);
    float attenuation = 1.f / (light.constant + light.linear * dist + light.quadratic * dist * dist);

    return diff * light.brightness * attenuation * light.color;
}

vec3 calculate_dir_light(dir_light light, vec3 n) {
    float diff = max(dot(normalize(n), normalize(-light.direction)), 0.f);
    return diff * light.brightness * light.color;
}

vec3 calculate_spot_light(spot_light light, vec3 p, vec3 n) {
    float theta = dot(normalize(p - light.position), normalize(light.direction));
    float epsilon = light.inner_cutoff - light.outer_cutoff;
    float intensity = clamp((theta - light.outer_cutoff) / epsilon, 0.f, 1.f);

    return intensity * light.brightness * light.color;
}


void main() {
    vec3 total_light = vec3(0.1f, 0.1f, 0.1f);

    for (int i = 0; i < clamp(num_point_lights, 0, 16); i++) {
        total_light += calculate_point_light(point_lights[i], pos, norm);
    }
    for (int i = 0; i < clamp(num_dir_lights, 0, 16); i++) {
        total_light += calculate_dir_light(dir_lights[i], norm);
    }
    for(int i = 0; i < clamp(num_spot_lights, 0, 16); i++) {
        total_light += calculate_spot_light(spot_lights[i], pos, norm);
    }

    frag_color = vec4(total_light, 1.f) * texture(diffuse, uv);
}
