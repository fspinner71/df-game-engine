#include <material.h>

#include <shader.h>
#include <assetmanager.h>

#include <scene.h>

Material::Material(int diffuse, int normal, int roughness, int metallic) 
: diffuse{diffuse}, normal{normal}, roughness{roughness}, metallic{metallic} {

}

Material::Material(const Material& other) 
:diffuse{other.diffuse}, normal{other.normal}, roughness{other.roughness}, metallic{other.metallic} {

}

void Material::bind(Scene* scene) const {
    Shader& shader {scene->get_shader_3d()}; 

    Texture* diffuse_tex{diffuse != -1 ? scene->get_texture(diffuse) : nullptr};
    Texture* normal_tex{normal != -1 ? scene->get_texture(normal) : nullptr};
    Texture* roughness_tex{roughness != -1 ? scene->get_texture(roughness) : nullptr};
    Texture* metallic_tex{metallic != -1 ? scene->get_texture(metallic) : nullptr};

    shader.bind();
    if (diffuse_tex) {
        diffuse_tex->bind(0);
        shader.set_uniform("diffuse", 0);
    }
    if (normal_tex) {
        normal_tex->bind(1);
        shader.set_uniform("normal", 1);
    }
    if(roughness_tex) {
        roughness_tex->bind(2);
        shader.set_uniform("roughness", 2);
    }
    if(metallic_tex) {
        metallic_tex->bind(3);
        shader.set_uniform("metallic", 3);
    }
}


