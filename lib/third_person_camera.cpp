#include <third_person_camera.h>
#include <iostream>

ThirdPersonCameraController::ThirdPersonCameraController(GameObject* target, glm::vec3 offset, float sensitivity, float distance) 
: m_target{target}, m_offset{offset}, m_sensitivity{sensitivity}, m_distance{distance} {

}

bool ThirdPersonCameraController::start() {
    m_trans = owner()->get_component<Transform>();
    if (!m_trans) {
        std::cout << "ThirdPersonCameraController could not find Transform component" << std::endl;
        return false;
    }


    return true;
}


void ThirdPersonCameraController::update(WindowState& state) {
    glm::vec3 target_pos {0.f, 0.f, 0.f};

    if (m_target) {
        Transform* target_trans {m_target->get_component<Transform>()};

        if (target_trans) {
            target_pos = target_trans->pos;
        }
    }

    m_yaw = std::fmod(m_yaw - m_sensitivity * (float)(state.mouse_dx/1000000), glm::two_pi<float>());
    m_pitch = glm::clamp(m_pitch + m_sensitivity * (float)(state.mouse_dy/1000000), -glm::half_pi<float>() + 0.1f, glm::half_pi<float>() - 0.1f);
 
    m_trans->pos = glm::vec3{m_distance * sin(m_yaw) * cos(m_pitch), m_distance * sin(m_pitch), m_distance * cos(m_yaw) * cos(m_pitch)} + target_pos;
 
    glm::quat yaw {glm::angleAxis(m_yaw + glm::pi<float>(), Camera::up)};  
    glm::quat pitch {glm::angleAxis(m_pitch + glm::pi<float>(), Camera::right)};
    glm::quat roll {glm::angleAxis(glm::pi<float>(), Camera::forward)};

    m_trans->rot = glm::normalize(yaw * pitch * roll);
}
