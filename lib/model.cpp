#include <model.h>

#include <iostream>

MeshRenderer::MeshRenderer(Mesh* mesh, Material mat)
: m_mesh{mesh}, m_material{mat} {

}

MeshRenderer::MeshRenderer(const MeshRenderer& other)
: m_mesh{other.m_mesh}, m_material{other.m_material} {

}

void MeshRenderer::mesh(Mesh* mesh) {
    m_mesh = mesh;
}

void MeshRenderer::material(Material mat) {
    m_material = mat;
}

Mesh* MeshRenderer::mesh() const {
    return m_mesh;
}

Material& MeshRenderer::material() {
    return m_material;
}

void MeshRenderer::draw(glm::mat4 view, glm::mat4 proj)  {
    m_material.bind();
    m_material.shader()->set_uniform("view", view);
    m_material.shader()->set_uniform("projection", proj);
    m_mesh->draw();
}

Model::Model(std::vector<std::pair<std::string, std::pair<Mesh*, Material>>> meshes) {
    for (auto& pair : meshes) {
        add_mesh(pair.second.first, pair.second.second, pair.first);
    }
}

Transform* Model::offset() {
    return &m_offset;
}

bool Model::add_mesh(Mesh* mesh, Material mat, std::string name) {
    if (m_meshes.contains(name)) {
        return false;
    }

    m_meshes.insert(std::pair<std::string, MeshRenderer>{name, MeshRenderer(mesh, mat)});
    return true;
}


void Model::draw(glm::mat4 view, glm::mat4 proj, glm::mat4 current_space) {
    Transform* trans {owner()->get_component<Transform>()};

    glm::mat4 model_mat {trans ? trans->matrix() * m_offset.matrix() : m_offset.matrix()};

    for (auto& pair : m_meshes) {
        pair.second.material().shader()->set_uniform("model", current_space * model_mat);
        pair.second.draw(view, proj);
    }
}

std::unordered_map<std::string, MeshRenderer>& Model::meshes() {
    return m_meshes;
}
