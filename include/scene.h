#ifndef SCENE_H
#define SCENE_H

#include <unordered_map>
#include <string>

#include <shader.h>
#include <camera.h>
#include <transform.h>
#include <collider.h>
#include <game_object.h>
#include <assetmanager.h>

#include <nlohmann/json.hpp>
#include <glm_json.h>
using json = nlohmann::json;



class Scene {
public:
    Scene();
    Scene(const char* file);
    ~Scene();
 
    int add_obj(std::string name="", int parent=0, int uuid=-1);
    void add_obj(GameObject* obj);
    GameObject* move_obj(int uuid);
    bool remove_obj(int uuid);
    GameObject* get_obj(int uuid);
    int get_obj_id(const std::string& name);

    void set_camera(int uuid);
    int get_camera();

    static void set_active(Scene* scene);
    static Scene* get_active();

    static bool static_start();
    static void static_update(WindowState& state);
    static void static_draw();

    bool start();
    void update(WindowState& state);
    void draw();

    Mesh* get_mesh(const std::string& name);
    Texture* get_texture(const std::string& name);
    Material* get_material(const std::string& name);
    Mesh* get_mesh(int i);
    Texture* get_texture(int i);
    Material* get_material(int i);

    int get_mesh_id(const std::string& name);
    int get_texture_id(const std::string& name);
    int get_material_id(const std::string& name);

    int add_mesh(const std::string& path, const std::string& name, int id);
    int add_texture(const std::string& path, const std::string& name, int id);
    int add_material(int diffuse_id, int normal_id, int roughness_id, int metallic_id, const std::string& name, int id);

    int add_mesh(Mesh* mesh, const std::string& name, int id);
    int add_texture(Texture* texture, const std::string& name, int id);
    Shader& get_shader_3d();

    void save(const char* file);

    const std::unordered_map<int, GameObject*> objects() const;

private:

    int m_camera {};

    std::unordered_map<int, GameObject*> m_objects {};
    AssetManager* m_asset_manager {};

    static Scene* active_scene;

    template<typename T>
    static void write_field(void* loc, const json& value) {
        *reinterpret_cast<T*>(loc) = value.get<T>();
    }
    template<typename T>
    static void read_field(void* loc, json& target) {
        target = *reinterpret_cast<T*>(loc);
    }
    void deserialize(int parent, const json& j);
    void serialize(GameObject* obj, json& j);
};

#endif
