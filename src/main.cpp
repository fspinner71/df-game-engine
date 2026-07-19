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

#include <imgui/imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>


int main() {
    Window window {};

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

    Scene scene("assets/scenes/scene.json");
    Scene::set_active(&scene);
    
    scene.save("assets/scenes/scene.json");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    window.mouse(false);

    glClearColor(0.1f, 0.1f, 0.1f, 1.f);
   
    if (!Scene::start()) {
        std::cout << "Scene failed to start" << std::endl;
        return -1;
    }

    Transform* wiz_transform {scene.get_obj(scene.get_obj_id("wizard"))->get_component<Transform>()};

    while (!window.should_close()) {
        WindowState state {window.update()};
        glfwPollEvents();

        wiz_transform->pos.y = 0.2 * std::sin(2 * state.elapsed) + 2;
        wiz_transform->rot = glm::quat(glm::vec3{0.f, state.elapsed * 3, 0.f});
        Scene::update(state);
 
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
 
        Scene::draw(); 
        
        glfwSwapBuffers(window.get());
    } 
   

    return 0;
}
