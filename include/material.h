#ifndef MATERIAL_H
#define MATERIAL_H

#include <texture.h>
#include <shader.h>

class Material {
public:
    Material(Shader* shader = nullptr, Texture* diffuse=nullptr, Texture* normal=nullptr, Texture* roughness=nullptr, Texture* metallic=nullptr);
    Material(const Material& other);

    void shader(Shader* shader);
    void diffuse(Texture* diffuse);
    void normal(Texture* normal);
    void roughness(Texture* roughness);
    void metallic(Texture* metallic);

    Shader* shader() const;

    void bind() const;
private:
    Shader* m_shader {};
    Texture* m_diffuse {};
    Texture* m_normal {};
    Texture* m_roughness {};
    Texture* m_metallic {};
};

#endif
