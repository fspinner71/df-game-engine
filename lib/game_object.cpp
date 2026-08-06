#include <game_object.h>
#include <scene.h>

#include <algorithm>


#include <iostream>
Component::Component()
: m_owner{} {
}

void Component::owner(GameObject* owner) {
    m_owner = owner;
}

GameObject* Component::owner() const {
    return m_owner;
}
GameObject::GameObject(int uuid, std::string name, int parent_id) 
: m_uuid{uuid}, name{name}, m_parent{parent_id} {
    parent(m_parent);
}

GameObject::~GameObject() {
   for (auto& component : m_components) {
       delete component.second;
   }     
}   

bool GameObject::start() {
    for (auto& component : m_components) {
        if (!component.second->start()) {
            return false;
        }
    }
    return true;
}

bool GameObject::remove_component(size_t id) {
    auto it {m_components.find(id)};
    if (it == m_components.end()) {
        return false;
    }

    Component* c {it->second};
    m_components.erase(it);

    delete c;
    return true;
}

int GameObject::parent() {
    return m_parent;
}

std::vector<int>& GameObject::children() {
    return m_children;
}

int GameObject::uuid() const {
    return m_uuid;
}

void GameObject::parent(int p) {
   parent(p, Scene::get_active()); 
}

void GameObject::parent(int p, Scene* scene) {
    if (!scene || p == m_uuid || p == -1 || m_parent == -1) {
        return;
    }

    GameObject* parent {scene->get_obj(p)};
    if (!parent || parent == this) {
        return;
    }

    GameObject* current_parent {scene->get_obj(m_parent)};
    std::vector<int>& siblings {current_parent->children()};

    auto it {std::find(siblings.begin(), siblings.end(), m_uuid)};

    if (it != siblings.end()) {
        siblings.erase(it);
    }

    parent->children().push_back(m_uuid);
    m_parent = p;
}

const std::unordered_map<size_t, Component*>& GameObject::components() {
    return m_components;
}

void GameObject::physics_update(WindowState& state) {
    Scene* scene {Scene::get_active()};
    for (auto& component : m_components) {
        component.second->physics_update(state);
    }
    for (int i : m_children) {
        scene->get_obj(i)->physics_update(state);
    }
}

void GameObject::update(WindowState& state) {
    Scene* scene {Scene::get_active()};
    for (auto& component : m_components) {

        component.second->update(state);
    }

    for (int i : m_children) {
        scene->get_obj(i)->update(state);
    }
}

#include <transform.h>
#include <camera.h>
#include <mesh_renderer.h>
#include <iostream>
void GameObject::draw(glm::mat4 view, glm::mat4 proj, const std::vector<int>* point_lights, const std::vector<int>* dir_lights, const std::vector<int>* spot_lights) { 

    Transform* trans {get_component<Transform>()};
    MeshRenderer* model {get_component<MeshRenderer>()};

    if (model && trans) {
        model->draw(view, proj, point_lights, dir_lights, spot_lights);
    }

    if (m_children.size() == 0 || !trans) {
        return;
    }

    for (int i : m_children) {
        GameObject* c {Scene::get_active()->get_obj(i)};
        if (!c) {
            continue;
        }

        c->draw(view, proj, point_lights, dir_lights, spot_lights);
    }
}
