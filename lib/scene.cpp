#include <scene.h>
#include <iostream>

#include <fstream>

#include <lights.h>
#include <assetmanager.h>

Scene* Scene::active_scene {};

Scene::Scene() {
    m_asset_manager = new AssetManager();
    GameObject* workspace {new GameObject(0, this, "workspace")};
    workspace->add_component<Transform>();
    m_objects[0] = workspace;
}

Scene::Scene(const char* file) {
    GameObject* workspace {new GameObject(0, this, "workspace")};
    workspace->add_component<Transform>();
    m_objects[0] = workspace;

    m_asset_manager = new AssetManager();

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

    for (auto& pair : j["meshes"].items()) {
        add_mesh(pair.value()["path"], pair.value()["name"], std::stoi(pair.key()));
    }
    for (auto& pair : j["textures"].items()) {
        add_texture(pair.value()["path"], pair.value()["name"], std::stoi(pair.key()));
    }
    for (auto& pair : j["materials"].items()) {
        add_material(
                pair.value()["diffuse_id"].get<int>(),
                pair.value()["normal_id"].get<int>(),
                pair.value()["roughness_id"].get<int>(),
                pair.value()["metallic_id"].get<int>(),
                pair.value()["name"], std::stoi(pair.key())
                );
    }

    deserialize(0, j); 

    set_camera(j["camera"]);

    for (auto& pair : m_objects) {
        pair.second->parent(pair.second->parent(), this);
    }
    std::cout << "Loaded scene from " << file << std::endl;
}

Scene::~Scene() {
    for (auto& pair : m_objects) {
        delete pair.second;
    }
    delete m_asset_manager;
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

    GameObject* obj {new GameObject(i, this, name, parent)};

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
    for (auto& pair : m_objects) {
        pair.second->parent(pair.second->parent());
    }

    for (auto& pair : m_objects) {
        if (!pair.second->start()) {
            return false;
        }
    }

    return true;
}

bool Scene::static_start() {
    if (!active_scene) {
        std::cout << "No active scene on start" << std::endl;
        return false;
    }
    return active_scene->start();
}

void Scene::update(WindowState& state) {
    get_obj(0)->update(state); 
    get_obj(0)->physics_update(state); 

    for (auto it {m_objects.begin()}; it != m_objects.end(); ++it) {
        Collider* c1 {it->second->get_component<Collider>()};
        if (!c1) {
            continue;
        }
        for (auto it2 {std::next(it)}; it2 != m_objects.end(); ++it2) {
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
        }
    } 

}

void Scene::static_update(WindowState& state) {
    if (!active_scene) {
        std::cout << "No active scene on update" << std::endl;
        return;
    }
    active_scene->update(state);
}

void Scene::draw() {
    if (!m_objects[m_camera]) {
        std::cout << "No active camera on draw" << std::endl;
        return;
    }


    Transform* trans {m_objects[m_camera]->get_component<Transform>()};
    Camera* cam {m_objects[m_camera]->get_component<Camera>()};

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

    Shader& shader {m_asset_manager->get_shader_3d()};

    int num_point {0};
    int num_dir {0};
    int num_spot {0};

    for (auto& pair : m_objects) {
        GameObject* obj {pair.second};

        PointLight* point {obj->get_component<PointLight>()};
        DirectionalLight* dir {obj->get_component<DirectionalLight>()};
        SpotLight* spot {obj->get_component<SpotLight>()};

        if (point) {
            point->bind(num_point++);
        }
        if (dir) {
            dir->bind(num_dir++);
        }
        if (spot) {
            spot->bind(num_spot++);
        }
    }

    shader.set_uniform("num_point_lights", num_point);
    shader.set_uniform("num_dir_lights", num_dir);
    shader.set_uniform("num_spot_lights", num_spot);

    shader.set_uniform("view", view);
    shader.set_uniform("projection", proj);

    m_objects[0]->draw();
}

void Scene::static_draw() {
    if (!active_scene) {
        std::cout << "No active scene on draw" << std::endl;
        return;
    }
    active_scene->draw();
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

Mesh* Scene::get_mesh(const std::string& name) {
    return m_asset_manager->get_mesh(name);
}
Texture* Scene::get_texture(const std::string& name) {
    return m_asset_manager->get_texture(name);
}
Material* Scene::get_material(const std::string& name) {
    return m_asset_manager->get_material(name);
}
Mesh* Scene::get_mesh(int i) {
    return m_asset_manager->get_mesh(i);
}
Texture* Scene::get_texture(int i) {
    return m_asset_manager->get_texture(i);
}
Material* Scene::get_material(int i) {
    return m_asset_manager->get_material(i);
}
int Scene::get_mesh_id(const std::string& name) {
    return m_asset_manager->get_mesh_id(name);
}
int Scene::get_texture_id(const std::string& name) {
    return m_asset_manager->get_texture_id(name);
}
int Scene::get_material_id(const std::string& name) {
    return m_asset_manager->get_material_id(name);
}

int Scene::add_mesh(const std::string& path, const std::string& name, int id) {
    return m_asset_manager->add_mesh(path, name, id);
}
int Scene::add_texture(const std::string& path, const std::string& name, int id) {
    return m_asset_manager->add_texture(path, name, id);
}
int Scene::add_material(int diffuse_id, int normal_id, int roughness_id, int metallic_id, const std::string& name, int id) {
    return m_asset_manager->add_material(diffuse_id, normal_id, roughness_id, metallic_id, name, id);
}
int Scene::add_mesh(Mesh* mesh, const std::string& name, int id) {
    return m_asset_manager->add_mesh(mesh, name, id);
}
int Scene::add_texture(Texture* texture, const std::string& name, int id) {
    return m_asset_manager->add_texture(texture, name, id);
}
Shader& Scene::get_shader_3d() {
    return m_asset_manager->get_shader_3d();
}

void Scene::save(const char* file) {
    json j {};

    j["objects"] = json::object();
    j["camera"] = m_camera;

    j["meshes"] = json::object();
    j["textures"] = json::object();
    j["materials"] = json::object();

    for (const auto& pair : m_asset_manager->mesh_ids()) {
        try {
            std::string key {std::to_string(pair.second)};
            const std::string& path {m_asset_manager->get_mesh_path(pair.second)};
            j["meshes"][key] = json::object();
            j["meshes"][key]["path"] = path;
            j["meshes"][key]["name"] = pair.first;
        } catch(std::exception& e) {
            std::cout << e.what() << std::endl;
            continue;
        } 
    }
    for (const auto& pair : m_asset_manager->texture_ids()) {
        try {
            std::string key {std::to_string(pair.second)};
            const std::string& path {m_asset_manager->get_texture_path(pair.second)};
            j["textures"][key] = json::object();
            j["textures"][key]["path"] = path;
            j["textures"][key]["name"] = pair.first;
        } catch(std::exception& e) {
            std::cout << e.what() << std::endl;
            continue;
        } 
    }
    for (const auto& pair : m_asset_manager->material_ids()) {
        Material* m {m_asset_manager->get_material(pair.second)};
        if (!m) {
            continue;
        }
        std::string key {std::to_string(pair.second)};
        j["materials"][key] = json::object();
        j["materials"][key]["name"] = pair.first;
        j["materials"][key]["diffuse_id"] = m->diffuse;
        j["materials"][key]["normal_id"] = m->normal;
        j["materials"][key]["roughness_id"] = m->roughness;
        j["materials"][key]["metallic_id"] = m->metallic;
    }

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
