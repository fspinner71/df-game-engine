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
#include <model.h>
#include <fps_camera.h>
#include <third_person_camera.h>
#include <character_controller.h>
#include <physics_body.h>
#include <mesh_collider.h>
#include <capsule_collider.h>

#include <scene.h>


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

    Shader shader {"assets/shaders/default.vert", "assets/shaders/default.frag"}; 

    unsigned wiz_mesh_id {asset_manager.add_mesh("assets/models/wizard.fbx", "wizard")};
    unsigned skel_mesh_id {asset_manager.add_mesh("assets/models/skeleton.fbx", "skeleton")};
    
    unsigned wiz_tex_id {asset_manager.add_texture("assets/textures/wizard.png", "wizard")};
    unsigned skel_tex_id {asset_manager.add_texture("assets/textures/skeleton_diffuse.png", "skeleton")};

    unsigned terrain_mesh_id {asset_manager.add_mesh("assets/models/terrain.fbx", "terrain")};
    unsigned terrain_tex_id {asset_manager.add_texture("assets/textures/castle.png", "terrain")};

    unsigned plr_mesh_id {asset_manager.add_mesh(Mesh::capsule(0.675f, 0.25f), "player")};

    Scene scene {};
    Scene::set_active(&scene);

    int terrain_id {scene.add_obj("terrain")};
    GameObject* terrain {scene.get_obj(terrain_id)};
    Transform* terrain_transform {terrain->add_component<Transform>()};
    Model* terrain_model {terrain->add_component<Model>()};
    MeshCollider* terrain_collider {terrain->add_component<MeshCollider>(asset_manager.get_mesh(terrain_mesh_id))};

    terrain_model->add_mesh(asset_manager.get_mesh(terrain_mesh_id), Material(&shader, asset_manager.get_texture(terrain_tex_id)), "terrain");
    terrain_model->offset()->rot = glm::quat(glm::vec3{-glm::half_pi<float>(), 0.f, 0.f});
    terrain_collider->offset()->rot = glm::quat(glm::vec3{-glm::half_pi<float>(), 0.f, 0.f});
    terrain_transform->pos.y = 1.f;

    int wiz_id {scene.add_obj("wizard")};
    GameObject* wizard {scene.get_obj(wiz_id)};
    Transform* wiz_transform {wizard->add_component<Transform>()};
    Model* wiz_model {wizard->add_component<Model>()};
    Transform* wiz_offset {wiz_model->offset()};

    wiz_model->add_mesh(asset_manager.get_mesh(wiz_mesh_id), Material(&shader, asset_manager.get_texture(wiz_tex_id)), "body");
    wiz_transform->pos = {0.5f, 0.5f, 0.f};

    wiz_offset->rot = glm::quat(glm::vec3{glm::half_pi<float>(), 0.f, -glm::pi<float>()});
    wiz_offset->scale = {0.01f, 0.01f, 0.01f};

    int skel_id {scene.add_obj("skeleton")};
    GameObject* skeleton {scene.get_obj(skel_id)};
    skeleton->parent(wiz_id);

    Transform* skel_transform {skeleton->add_component<Transform>()};
    Model* skel_model {skeleton->add_component<Model>()};
    Transform* skel_offset {skel_model->offset()};
    
    skel_model->add_mesh(asset_manager.get_mesh(skel_mesh_id), Material(&shader, asset_manager.get_texture(skel_tex_id)), "body");
    skel_transform->pos = {-0.5f, 0.f, 0.f};
    skel_transform->rot = glm::quat(glm::vec3{-glm::half_pi<float>(), 0.f, 0.f});

    skel_offset->scale = {0.15f, 0.15f, 0.15f};

    int plr_id {scene.add_obj("player")};
    GameObject* player {scene.get_obj(plr_id)};
    Transform* plr_transform {player->add_component<Transform>()};
    CharacterController* plr_contr {player->add_component<CharacterController>(2.5, 5)};
    Model* plr_model {player->add_component<Model>()};
    PhysicsBody* plr_phys {player->add_component<PhysicsBody>()};
    CapsuleCollider* plr_collider {player->add_component<CapsuleCollider>(0.675f, 0.25f)};

    plr_model->add_mesh(asset_manager.get_mesh(wiz_mesh_id), Material(&shader, asset_manager.get_texture(wiz_tex_id)), "body");
    plr_model->offset()->rot = glm::quat(glm::vec3{-glm::half_pi<float>(), 0.f, 0.f});
    plr_model->offset()->scale = glm::vec3{0.01f, 0.01f, 0.01f};
    plr_model->offset()->pos = glm::vec3{0.f, 0.2f, 0.f};

    plr_transform->pos = glm::vec3{0.f, 4.f, 2.f};

    int cam_id {scene.add_obj("camera")};
    GameObject* cam {scene.get_obj(cam_id)};
    Transform* cam_trans {cam->add_component<Transform>()};
    Camera* cam_cam {cam->add_component<Camera>(glm::pi<float>()/4, (float)width / (float)height)};
    ThirdPersonCameraController* cam_contr {cam->add_component<ThirdPersonCameraController>(player, glm::vec3{0.f, 0.f, 0.f}, 500,5)};

    scene.set_camera(cam_id);


    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    window.mouse(false);

    glClearColor(0.1f, 0.1f, 0.1f, 1.f);
   
    if (!Scene::start()) {
        std::cout << "Scene failed to start" << std::endl;
        return -1;
    }

    while (!window.should_close()) {
        WindowState state {window.update()};
        glfwPollEvents();

        wiz_transform->pos.y = 0.2 * std::sin(2 * state.elapsed) + 2;
        wiz_transform->rot = glm::quat(glm::vec3{0.f, state.elapsed * 3, 0.f});
        Scene::update(state);
    

        Collision c {plr_collider->test_mesh(terrain_collider)};
        if (c.collided) {
            plr_phys->resolve(c.depth, c.normal);
        }


  
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
 
        Scene::draw(); 

        glfwSwapBuffers(window.get());
    }
    
    return 0;
}
