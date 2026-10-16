#include <mesh_renderer.h>
#include <scene.h>
#include <lights.h>

REGISTER_COMPONENT(MeshRenderer, MeshRenderer::name)


MeshRenderer::MeshRenderer(const MeshRenderer& other)
: mesh{other.mesh}, material{other.material} {

}

#include <iostream>
void MeshRenderer::draw()  {
    Scene* scene {owner()->scene()};
    Mesh* mesh_obj {scene->get_mesh(mesh)};
    Material* mat_obj {scene->get_material(material)};

    if (!mesh_obj || !mat_obj) {
        return;
    }

    Transform* trans {owner()->get_component<Transform>()};

    glm::mat4 model_mat {trans ? trans->world_matrix() : glm::identity<glm::mat4>()};
    glm::mat3 normal_mat {(glm::mat3)glm::transpose(glm::inverse(model_mat))};

    Shader& shader {scene->get_shader_3d()};

    mat_obj->bind(scene);
    shader.set_uniform("model", model_mat);
    shader.set_uniform("normal_mat", normal_mat);

    mesh_obj->draw();
}

