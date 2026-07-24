#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <window.h>
#include <shader.h>
#include <mesh.h>
#include <texture.h>
#include <material.h>
#include <assetmanager.h>
#include <game_object.h>

#include <transform.h>
#include <camera.h>
#include <mesh_renderer.h>
#include <fps_camera.h>
#include <third_person_camera.h>
#include <character_controller.h>
#include <physics_body.h>
#include <mesh_collider.h>
#include <capsule_collider.h>

#include <scene.h>


int main() {
    Window window {};
    Window::set_main(&window);

    int width {1600};
    int height {1600};
    try {
        window.init(width, height, "DF");
    } catch (std::exception& e) {
        std::cout << e.what() << std::endl;
        return -1;
    }

    AssetManager asset_manager {};
    AssetManager::set_active(&asset_manager);

    Shader shader {"assets/shaders/default.vert", "assets/shaders/default.frag"}; 

    int shader_id {asset_manager.add_shader("assets/shaders/default.vert", "assets/shaders/default.frag", "default")};

    int wiz_mesh_id {asset_manager.add_mesh("assets/models/wizard.fbx", "wizard")};
    int skel_mesh_id {asset_manager.add_mesh("assets/models/skeleton.fbx", "skeleton")};
    
    int wiz_tex_id {asset_manager.add_texture("assets/textures/wizard.png", "wizard")};
    int skel_tex_id {asset_manager.add_texture("assets/textures/skeleton_diffuse.png", "skeleton")};

    int terrain_mesh_id {asset_manager.add_mesh("assets/models/terrain.fbx", "terrain")};
    int terrain_tex_id {asset_manager.add_texture("assets/textures/castle.png", "terrain")};

    int plr_mesh_id {asset_manager.add_mesh(Mesh::capsule(0.675f, 0.25f), "player")};

    int wiz_mat_id {asset_manager.add_material(IDMaterial{shader_id, wiz_tex_id}, "wizard")};
    int skel_mat_id {asset_manager.add_material(IDMaterial{shader_id, skel_tex_id}, "skeleton")};
    int terrain_mat_id {asset_manager.add_material(IDMaterial{shader_id, terrain_tex_id}, "terrain")};

    window.load_scene("assets/scenes/scene.json");

    while (!window.should_close()) {
        WindowState state {window.update()};
    } 
   

    return 0;
}
