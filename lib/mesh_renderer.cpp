#include <mesh_renderer.h>
#include <scene.h>
#include <lights.h>

REGISTER_COMPONENT(MeshRenderer, MeshRenderer::name)


MeshRenderer::MeshRenderer(const MeshRenderer& other)
: mesh{other.mesh}, material{other.material} {

}

#include <iostream>
void MeshRenderer::draw(glm::mat4 view, glm::mat4 proj,  const std::vector<int>* point_lights,  const std::vector<int>* dir_lights, const std::vector<int>* spot_lights)  {
    Mesh* mesh_obj {AssetManager::get_active()->get_mesh(mesh)};
    Material* mat_obj {AssetManager::get_active()->get_material(material)};

    if (!mesh_obj || !mat_obj || !mat_obj->shader()) {
        return;
    }

    Transform* trans {owner()->get_component<Transform>()};

    glm::mat4 model_mat {trans ? trans->world_matrix() : glm::identity<glm::mat4>()};
    glm::mat3 normal_mat {(glm::mat3)glm::transpose(glm::inverse(model_mat))};

    Shader* shader {mat_obj->shader()};
    Scene* scene {Scene::get_active()};

    mat_obj->bind();
    shader->set_uniform("model", model_mat);
    shader->set_uniform("view", view);
    shader->set_uniform("projection", proj);
    shader->set_uniform("normal_mat", normal_mat);
    if (point_lights) {
        for (int i {0}; i < point_lights->size(); ++i) {
            scene->get_obj(point_lights->at(i))->get_component<PointLight>()->bind(*shader, i);
        }
        shader->set_uniform("num_point_lights", point_lights->size());
    }
    if (dir_lights) {
        for (int i {0}; i < dir_lights->size(); ++i) {
            scene->get_obj(dir_lights->at(i))->get_component<DirectionalLight>()->bind(*shader, i);
        }
        shader->set_uniform("num_dir_lights", dir_lights->size());
    }
    if (spot_lights) {
        for (int i {0}; i < spot_lights->size(); ++i) {
            scene->get_obj(spot_lights->at(i))->get_component<SpotLight>()->bind(*shader, i);
        }
        shader->set_uniform("num_spot_lights", spot_lights->size());
    }


    mesh_obj->draw();
}

