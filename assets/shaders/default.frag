#version 330

in vec2 uv;

out vec4 frag_color;

uniform sampler2D diffuse;
uniform sampler2D normal;
uniform sampler2D roughness;
uniform sampler2D metallic;

void main() {
    frag_color = texture(diffuse, uv);
}
