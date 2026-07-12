#include <material.h>

Material::Material(Shader* shader, Texture* diffuse, Texture* normal, Texture* roughness, Texture* metallic) 
: m_shader{shader}, m_diffuse{diffuse}, m_normal{normal}, m_roughness{roughness}, m_metallic{metallic} {

}

Material::Material(const Material& other) 
: m_shader{other.m_shader}, m_diffuse{other.m_diffuse}, m_normal{other.m_normal}, m_roughness{other.m_roughness}, m_metallic{other.m_metallic} {

}

void Material::bind() const {
    if (!m_shader) {
        return;
    }
    m_shader->bind();
    if (m_diffuse) {
        m_diffuse->bind(0);
        m_shader->set_uniform("diffuse", 0);
    }
    if (m_normal) {
        m_normal->bind(1);
        m_shader->set_uniform("normal", 1);
    }
    if(m_roughness) {
        m_roughness->bind(2);
        m_shader->set_uniform("roughness", 2);
    }
    if(m_metallic) {
        m_metallic->bind(3);
        m_shader->set_uniform("metallic", 3);
    }
}


void Material::diffuse(Texture* diffuse) {
    m_diffuse = diffuse;
}
void Material::normal(Texture* normal) {
    m_normal = normal;
}
void Material::roughness(Texture* roughness) {
    m_roughness = roughness;
}
void Material::metallic(Texture* metallic) {
    m_metallic = metallic;
}
void Material::shader(Shader* shader) {
    m_shader = shader;
}

Shader* Material::shader() const {
    return m_shader;
}
