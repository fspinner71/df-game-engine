#include <fps_camera.h>
#include <iostream>

REGISTER_COMPONENT(FPSCameraController, FPSCameraController::name)

FPSCameraController::FPSCameraController(float sensitivity)
: sensitivity{sensitivity} {

}

bool FPSCameraController::start() {
    m_trans = owner()->get_component<Transform>();

    if (!m_trans) {
        std::cout << "FPSCameraController could not find Transform component" << std::endl;
        return false;
    }

    glm::vec3 forward {m_trans->rot * Camera::forward};

    m_pitch = asin(forward.y);
    m_yaw = atan2(forward.x, -forward.z);

    return true;
}


void FPSCameraController::update(WindowState& state) {
 

    m_yaw = std::fmod(m_yaw - sensitivity * (float)(state.mouse_dx/1000000), glm::two_pi<float>());
    m_pitch = glm::clamp(m_pitch - sensitivity * (float)(state.mouse_dy/1000000), -glm::half_pi<float>() + 0.1f, glm::half_pi<float>() - 0.1f);

    glm::quat yaw {glm::angleAxis(m_yaw, Camera::up)};
    glm::quat pitch {glm::angleAxis(m_pitch, Camera::right)};

    m_trans->rot = glm::normalize(yaw * pitch);
}
