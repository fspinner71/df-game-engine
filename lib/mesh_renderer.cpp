#include <mesh_renderer.h>


MeshRenderer::MeshRenderer(int mesh, int mat)
: mesh{mesh}, material{mat} {

}

MeshRenderer::MeshRenderer(const MeshRenderer& other)
: mesh{other.mesh}, material{other.material} {

}

void MeshRenderer::draw(glm::mat4 view, glm::mat4 proj, glm::mat4 current_space)  {
    Mesh* mesh_obj {AssetManager::get_active()->get_mesh(mesh)};
    Material* mat_obj {AssetManager::get_active()->get_material(material)};

    if (!mesh_obj || !mat_obj || !mat_obj->shader()) {
        return;
    }

    Transform* trans {owner()->get_component<Transform>()};

    glm::mat4 model_mat {trans ? trans->matrix() : glm::identity<glm::mat4>()};

    mat_obj->bind();
    mat_obj->shader()->set_uniform("model", current_space * model_mat);
    mat_obj->shader()->set_uniform("view", view);
    mat_obj->shader()->set_uniform("projection", proj);
    mesh_obj->draw();
}

