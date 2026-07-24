#include <third_person_camera.h>
#include <scene.h>
#include <iostream>

#include <window.h>

REGISTER_COMPONENT(ThirdPersonCameraController, ThirdPersonCameraController::name)

bool ThirdPersonCameraController::start() {
    m_trans = owner()->get_component<Transform>();
    if (!m_trans) {
        std::cout << "ThirdPersonCameraController could not find Transform component" << std::endl;
        return false;
    }


    return true;
}


void ThirdPersonCameraController::update(WindowState& state) {

    if (state.mouse_just_pressed[GLFW_MOUSE_BUTTON_LEFT]) {
        m_locked = true;
        Window::get_main()->mouse(false);
    } else if (state.mouse_just_unpressed[GLFW_MOUSE_BUTTON_LEFT]) {
        m_locked = false;
        Window::get_main()->mouse(true);
    }

    glm::vec3 target_pos {0.f, 0.f, 0.f};

    GameObject* target_obj {Scene::get_active()->get_obj(target)};

    if (target_obj) {
        Transform* target_trans {target_obj->get_component<Transform>()};

        if (target_trans) {
            target_pos = target_trans->pos;
        }
    }

    if (state.just_pressed[GLFW_KEY_I]) {
        distance /= 1.2f;
    }
    if (state.just_pressed[GLFW_KEY_O]) {
        distance *= 1.2f;
    }

    if (m_locked) {
        m_yaw = std::fmod(m_yaw - sensitivity * (float)(state.mouse_dx/1000000), glm::two_pi<float>());
        m_pitch = glm::clamp(m_pitch + sensitivity * (float)(state.mouse_dy/1000000), -glm::half_pi<float>() + 0.1f, glm::half_pi<float>() - 0.1f);
    }
     
    m_trans->pos = glm::vec3{distance * sin(m_yaw) * cos(m_pitch), distance * sin(m_pitch), distance * cos(m_yaw) * cos(m_pitch)} + target_pos;
 
    glm::quat yaw {glm::angleAxis(m_yaw + glm::pi<float>(), Camera::up)};  
    glm::quat pitch {glm::angleAxis(m_pitch + glm::pi<float>(), Camera::right)};
    glm::quat roll {glm::angleAxis(glm::pi<float>(), Camera::forward)};

    m_trans->rot = glm::normalize(yaw * pitch * roll);
}
