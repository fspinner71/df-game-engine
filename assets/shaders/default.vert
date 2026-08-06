#version 330
layout (location = 0) in vec3 a_pos;
layout (location = 1) in vec3 a_normal;
layout (location = 2) in vec2 a_uv;

out vec2 uv;
out vec3 norm;
out vec3 pos;

uniform mat3 normal_mat;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    uv = a_uv;
    norm = normal_mat * a_normal;
    pos = (model * vec4(a_pos, 1.f)).xyz;
    gl_Position = projection * view * model * vec4(a_pos, 1.f);
}
