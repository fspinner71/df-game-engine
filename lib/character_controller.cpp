#include <character_controller.h>
#include <iostream>

#include <scene.h>

CharacterController::CharacterController(float speed, float jump_vel, float rot_speed) 
: m_speed {speed}, m_jump_vel{jump_vel}, m_rot_speed{rot_speed} {

}

bool CharacterController::start() {
    m_trans = owner()->get_component<Transform>();
    if (!m_trans) {
        std::cout << "CharacterController could not find Transform component" << std::endl;
        return false;
    }
    
    m_phys = owner()->get_component<PhysicsBody>();
    if (!m_phys) {
        std::cout << "CharacterController could not find PhysicsBody component" << std::endl;
        return false;
    }

    return true;
}

void CharacterController::update(WindowState& state) {
    GameObject* cam_obj {Scene::get_active()->get_obj(Scene::get_active()->get_camera())};

    if (!cam_obj) {
        std::cout << "No active camera object" << std::endl;
        return;
    }
    
    Transform* cam_trans {cam_obj->get_component<Transform>()};

    if (!cam_trans) {
        std::cout << "Active camera object does not have a Transform component" << std::endl;
        return;
    }

    glm::vec3 forward {glm::normalize((cam_trans->rot * Camera::forward) * glm::vec3{1.f, 0.f, 1.f})};
    glm::vec3 right {glm::normalize((cam_trans->rot * Camera::right) * glm::vec3{1.f, 0.f, 1.f})};

    glm::vec3 desired_vel {0.f, 0.f, 0.f};
    
    if (state.keystates[GLFW_KEY_W] == GLFW_PRESS) {
        desired_vel += forward;
    }
    if (state.keystates[GLFW_KEY_A] == GLFW_PRESS) {
        desired_vel += -right;
    }
    if (state.keystates[GLFW_KEY_S] == GLFW_PRESS) {
        desired_vel += -forward;
    }
    if (state.keystates[GLFW_KEY_D] == GLFW_PRESS) {
        desired_vel += right;
    }

    if (glm::length(desired_vel) > 0.1) {
        desired_vel = glm::normalize(desired_vel) * m_speed;
    }


    m_phys->velocity.x = desired_vel.x;
    m_phys->velocity.z = desired_vel.z;

    if (state.keystates[GLFW_KEY_SPACE] == GLFW_PRESS && m_trans->pos.y <= 0.001f) {
        m_phys->velocity.y += m_jump_vel;
    }
    
    if (glm::length(m_phys->velocity * glm::vec3{1.f, 0.f, 1.f}) > 0.1) {
        glm::quat target_rot {glm::quat(glm::vec3{0.f, -atan2(m_phys->velocity.z, m_phys->velocity.x) - glm::half_pi<float>(), 0.f})};
        m_trans->rot = glm::slerp(m_trans->rot, target_rot, m_rot_speed * (float)state.delta); 
    }
}
