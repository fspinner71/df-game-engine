#include <scene.h>
#include <iostream>

Scene* Scene::active_scene {};

Scene::Scene() {
    GameObject* workspace {new GameObject(0, "workspace")};
    workspace->add_component<Transform>();
    m_objects[0] = workspace;
}

Scene::~Scene() {
    for (auto& pair : m_objects) {
        delete pair.second;
    }
}

int Scene::add_obj(std::string name, int parent) {
    unsigned i {0};
    while (m_objects[i]) {
        ++i;
    }

    GameObject* obj {new GameObject(i, name, parent)};



    m_objects[i] = obj;

    return i;
}

GameObject* Scene::get_obj(int uuid) {
    auto it {m_objects.find(uuid)};

    if (it == m_objects.end()) {
        return nullptr;
    }

    return it->second;
}

int Scene::get_obj_id(std::string& name) {
    for (auto& pair : m_objects) {
        if (pair.second->name == name) {
            return pair.first;
        }
    }
    return -1;
}

bool Scene::remove_obj(int uuid) {
    auto it {m_objects.find(uuid)};
    if (it == m_objects.end()) {
        return false;
    }

    delete it->second;
    m_objects.erase(it);

    return true;
}

void Scene::set_active(Scene* scene) {
    active_scene = scene;
}

Scene* Scene::get_active() {
    if (!active_scene) {
        std::cout << "No active scene set" << std::endl;
    }
    return active_scene;
}

bool Scene::start() {
    if (!active_scene) {
        std::cout << "No active scene on start" << std::endl;
        return false;
    }

    for (auto& pair : active_scene->m_objects) {
        pair.second->parent(pair.second->parent());
    }

    for (auto& pair : active_scene->m_objects) {
        if (!pair.second->start()) {
            return false;
        }
    }

    return true;
}

void Scene::update(WindowState& state) {
    if (!active_scene) {
        std::cout << "No active scene on update" << std::endl;
        return;
    }
    for (auto& pair : active_scene->m_objects) {
        pair.second->update(state);
    }
    for (auto& pair : active_scene->m_objects) {
        pair.second->physics_update(state);
    }
}

void Scene::draw() {
    if (!active_scene) {
        std::cout << "No active scene on draw" << std::endl;
        return;
    }
    if (!active_scene->m_objects[active_scene->m_camera]) {
        return;
    }

    Transform* trans {active_scene->m_objects[active_scene->m_camera]->get_component<Transform>()};
    Camera* cam {active_scene->m_objects[active_scene->m_camera]->get_component<Camera>()};

    if (!trans) {
        std::cout << "Active camera does not have a Transform component" << std::endl;
        return;
    }
    if (!cam) {
        std::cout << "Active camera does not have a Camera component" << std::endl;
        return;
    }

    glm::vec3 forward {trans->rot * Camera::forward};
    glm::vec3 up {trans->rot * Camera::up};

    glm::mat4 view {glm::lookAt(trans->pos, trans->pos + forward, up)};
    glm::mat4 proj {cam->get_projection()};

    active_scene->m_objects[0]->draw(view, proj, active_scene->m_objects[0]->get_component<Transform>()->matrix());
}

void Scene::set_camera(int uuid) {
    GameObject* camera {m_objects[uuid]};
    if (!camera || !camera->get_component<Camera>()) {
        return;
    }
    m_camera = uuid;
}

int Scene::get_camera() {
    return m_camera;
}
