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

    window.load_scene("assets/scenes/scene.json");

    while (!window.should_close()) {
        WindowState state {window.update()};
    } 
   

    return 0;
}
