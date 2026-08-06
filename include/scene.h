#ifndef SCENE_H
#define SCENE_H

#include <unordered_map>
#include <string>

#include <shader.h>
#include <camera.h>
#include <transform.h>
#include <collider.h>
#include <game_object.h>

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

    static bool start();
    static void update(WindowState& state);

    static void draw();

    void save(const char* file);

    const std::unordered_map<int, GameObject*> objects() const;

private:
    int m_camera {};

    std::vector<int> point_lights {};
    std::vector<int> dir_lights {};
    std::vector<int> spot_lights {};

    std::unordered_map<int, GameObject*> m_objects {};

    static Scene* active_scene;

    template<typename T>
    void write_field(void* loc, const json& value) {
        *reinterpret_cast<T*>(loc) = value.get<T>();
    }
    template<typename T>
    void read_field(void* loc, json& target) {
        target = *reinterpret_cast<T*>(loc);
    }
    void deserialize(int parent, const json& j);
    void serialize(GameObject* obj, json& j);
};

#endif
