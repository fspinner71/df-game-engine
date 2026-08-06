#include <scene.h>
#include <iostream>

#include <fstream>

#include <lights.h>

Scene* Scene::active_scene {};

Scene::Scene() {
    GameObject* workspace {new GameObject(0, "workspace")};
    workspace->add_component<Transform>();
    m_objects[0] = workspace;
}

Scene::Scene(const char* file) {
    
    std::ifstream f {file};
    if (!f) {
        std::cout << "Could not open file " << file << std::endl;
        return;
    }
    json j {};
    f >> j;
    if (f.fail()) {
        std::cout << "Failed to parse file " << file << std::endl;
        return;
    }

    GameObject* workspace {new GameObject(0, "workspace")};
    workspace->add_component<Transform>();
    m_objects[0] = workspace;

    deserialize(0, j); 

    set_camera(j["camera"]);

    for (auto& pair : m_objects) {
        pair.second->parent(pair.second->parent(), this);
    }

    point_lights.reserve(16);
    dir_lights.reserve(16);
    spot_lights.reserve(16);

    std::cout << "Loaded scene from " << file << std::endl;
}

Scene::~Scene() {
    for (auto& pair : m_objects) {
        delete pair.second;
    }
}

const std::unordered_map<int, GameObject*> Scene::objects() const {
    return m_objects;
}

int Scene::add_obj(std::string name, int parent, int uuid) {

    unsigned i {0};
    if (uuid != -1 && get_obj(uuid)) {
        std::cout << "Object with uuid " << uuid << "already exists" << std::endl;
    } else if (uuid != -1) {
        i = uuid;
    } else if (uuid == -1 || m_objects[i]) {
        while (m_objects[i]) {
            ++i;
        }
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

int Scene::get_obj_id(const std::string& name) {
    for (auto& pair : m_objects) {
        if (pair.second->name == name) {
            return pair.first;
        }
    }
    return -1;
}

void Scene::add_obj(GameObject* obj) {
    if (m_objects.contains(obj->uuid())) {
        return;
    }

    obj->parent(obj->parent());
    m_objects[obj->uuid()] = obj;
}

GameObject* Scene::move_obj(int uuid) {

    auto it {m_objects.find(uuid)};

    if (it == m_objects.end()) {
        return nullptr;
    }

    GameObject* obj {it->second};

    obj->parent(0);
    std::vector<int>& children {m_objects[0]->children()};
    children.erase(std::find(children.begin(), children.end(), uuid));

    m_objects.erase(it);

    return obj;
}

bool Scene::remove_obj(int uuid) {
    auto it {m_objects.find(uuid)};
    if (it == m_objects.end()) {
        return false;
    }

    GameObject* obj {it->second};

    obj->parent(0);
    std::vector<int>& children {m_objects[0]->children()};
    children.erase(std::find(children.begin(), children.end(), uuid));


    m_objects.erase(it);
    delete obj;

    return true;
}

void Scene::set_active(Scene* scene) {
    active_scene = scene;
}

Scene* Scene::get_active() {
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
    active_scene->get_obj(0)->update(state); 
    active_scene->get_obj(0)->physics_update(state); 

    for (auto it {active_scene->m_objects.begin()}; it != active_scene->m_objects.end(); ++it) {
        Collider* c1 {it->second->get_component<Collider>()};
        if (!c1) {
            continue;
        }
        for (auto it2 {std::next(it)}; it2 != active_scene->m_objects.end(); ++it2) {
            Collider* c2 {it2->second->get_component<Collider>()};
            if (!c2) {
                continue;
            }

            Collision c {c1->test(c2)};
            if (!c.collided) {
                continue;
            }

            PhysicsBody* p1 {it->second->get_component<PhysicsBody>()};
            if (p1) {
                p1->resolve(c.depth, c.normal);
            }

            PhysicsBody* p2 {it2->second->get_component<PhysicsBody>()};
            if (p2) {
                p2->resolve(c.depth, -c.normal);
            }

            ++it2;
        }
    } 

}

void Scene::draw() {
    if (!active_scene) {
        std::cout << "No active scene on draw" << std::endl;
        return;
    }
    if (!active_scene->m_objects[active_scene->m_camera]) {
        std::cout << "No active camera on draw" << std::endl;
        return;
    }


    active_scene->point_lights.clear();
    active_scene->dir_lights.clear();
    active_scene->spot_lights.clear();

    for (auto& pair : active_scene->m_objects) {
        GameObject* obj {pair.second};

        PointLight* point {obj->get_component<PointLight>()};
        DirectionalLight* dir {obj->get_component<DirectionalLight>()};
        SpotLight* spot {obj->get_component<SpotLight>()};

        if (point) {
            active_scene->point_lights.push_back(pair.first);
        }
        if (dir) {
            active_scene->dir_lights.push_back(pair.first);
        }
        if (spot) {
            active_scene->spot_lights.push_back(pair.first);
        }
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

    active_scene->m_objects[0]->draw(view, proj, &(active_scene->point_lights), &(active_scene->dir_lights), &(active_scene->spot_lights));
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

void Scene::save(const char* file) {
    json j {};

    j["objects"] = json::object();
    j["camera"] = m_camera;

    for (int child : m_objects[0]->children()) {
        serialize(m_objects[child], j["objects"]);
    }

    std::ofstream f {file};
    if (!f) {
        std::cout << "Failed to open/create file " << file << std::endl;
        f.close();
        return;
    }
    f << std::setw(4) << j;
    if (f.fail()) {
        std::cout << "Failed to save scene to " << file << std::endl;
    } else {
        std::cout << "Saved scene to " << file << std::endl;
    }
    f.close();
}

void Scene::serialize(GameObject* obj, json& j) {
    std::string uuid {std::to_string(obj->uuid())};
    j[uuid] = {
        {"name", obj->name},
        {"components", json::object()}
    };

    for (auto& pair : obj->components()) {
        Component* comp {pair.second};
        j[uuid]["components"][comp->get_name()] = json::object();
        json& j2 {j[uuid]["components"][comp->get_name()]};

        for (const Field& field : comp->get_fields()) {
            void* loc {reinterpret_cast<char*>(comp) + field.location};
            json& target {j2[field.name]};

            switch(field.type) {
            case FieldType::Int:    read_field<int>(loc, target);   break;
            case FieldType::Float:  read_field<float>(loc, target); break;
            case FieldType::Bool:   read_field<bool>(loc, target);  break;
            case FieldType::String: read_field<std::string>(loc, target);   break;
            case FieldType::Vec2:   read_field<glm::vec2>(loc, target); break;
            case FieldType::Vec3:   read_field<glm::vec3>(loc, target); break;
            case FieldType::Vec4:   read_field<glm::vec4>(loc, target); break;
            case FieldType::Quat:   read_field<glm::quat>(loc, target); break;
            case FieldType::GameObjectID:   read_field<int>(loc, target);   break;
            case FieldType::MeshID:     read_field<int>(loc, target);   break;
            case FieldType::TextureID:  read_field<int>(loc, target);   break;
            case FieldType::MaterialID: read_field<int>(loc, target);   break;
            case FieldType::Color3: read_field<glm::vec3>(loc, target); break;
            }
        }
    }

    j[uuid]["objects"] = json::object();
    for (int child : obj->children()) {
        serialize(m_objects[child], j[uuid]["objects"]);
    }
}

void Scene::deserialize(int parent, const json& j) {
    for (auto& pair : j["objects"].items()) {
        int uuid {std::stoi(pair.key())};
        const json& obj_data {pair.value()};

        GameObject* obj {get_obj(add_obj(obj_data["name"], parent, uuid))};

        for (auto& comp_pair : j["objects"][pair.key()]["components"].items()) {
            Component* comp {ComponentRegistry::instance().create(obj, comp_pair.key())}; 

            const json& comp_data {comp_pair.value()};

            for (const Field& field : comp->get_fields()) {
                if (!comp_data.contains(field.name)) {
                    continue;
                }

                const json& field_data {comp_data[field.name]};
                void* loc {reinterpret_cast<char*>(comp) + field.location};

                switch(field.type) {
                case FieldType::Int:    write_field<int>(loc, field_data);  break;
                case FieldType::Float:  write_field<float>(loc, field_data);    break;
                case FieldType::Bool:   write_field<bool>(loc, field_data); break;
                case FieldType::String: write_field<std::string>(loc, field_data);  break;
                case FieldType::Vec2:   write_field<glm::vec2>(loc, field_data);    break;
                case FieldType::Vec3:   write_field<glm::vec3>(loc, field_data);    break;
                case FieldType::Vec4:   write_field<glm::vec4>(loc, field_data);    break;
                case FieldType::Quat:   write_field<glm::quat>(loc, field_data);    break;
                case FieldType::GameObjectID:   write_field<int>(loc, field_data);  break;
                case FieldType::MeshID: write_field<int>(loc, field_data);  break;
                case FieldType::TextureID:  write_field<int>(loc, field_data);  break;
                case FieldType::MaterialID: write_field<int>(loc, field_data);  break;
                case FieldType::Color3: write_field<glm::vec3>(loc, field_data);    break;
                }
            }
        }

        deserialize(uuid, obj_data);
    }  
}
