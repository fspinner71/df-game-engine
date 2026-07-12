#ifndef SCENE_H
#define SCENE_H

#include <unordered_map>
#include <string>

#include <shader.h>
#include <camera.h>
#include <transform.h>
#include <game_object.h>

class Scene {
public:
    Scene();
    ~Scene();
 
    int add_obj(std::string name="", int parent=0);
    bool remove_obj(int uuid);
    GameObject* get_obj(int uuid);
    int get_obj_id(std::string& name);

    void set_camera(int uuid);
    int get_camera();

    static void set_active(Scene* scene);
    static Scene* get_active();

    static bool start();
    static void update(WindowState& state);

    static void draw();

private:
    int m_camera {};

    std::unordered_map<int, GameObject*> m_objects {};

    static Scene* active_scene;
};

#endif
