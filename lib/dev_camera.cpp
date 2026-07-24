#include <dev_camera.h>
#include <iostream>

REGISTER_COMPONENT(DevCameraController, DevCameraController::name)

DevCameraController::DevCameraController(float sensitivity, float speed)
: sensitivity{sensitivity}, speed{speed} {

}

bool DevCameraController::start() {
    m_trans = owner()->get_component<Transform>();

    if (!m_trans) {
        std::cout << "DevCameraController could not find Transform component" << std::endl;
        return false;
    }

    glm::vec3 forward {m_trans->rot * Camera::forward};

    m_pitch = asin(forward.y);
    m_yaw = atan2(forward.x, -forward.z);

    return true;
}


void DevCameraController::update(WindowState& state) { 
    if (state.mouse_just_pressed[GLFW_MOUSE_BUTTON_LEFT]) {
        m_locked = true;
        Window::get_main()->mouse(false);
    } else if (state.mouse_just_unpressed[GLFW_MOUSE_BUTTON_LEFT]) {
        m_locked = false;
        Window::get_main()->mouse(true);
    }
    if (m_locked) {
        m_yaw = std::fmod(m_yaw - sensitivity * (float)(state.mouse_dx/1000000), glm::two_pi<float>());
        m_pitch = glm::clamp(m_pitch - sensitivity * (float)(state.mouse_dy/1000000), -glm::half_pi<float>() + 0.1f, glm::half_pi<float>() - 0.1f);
    }

    glm::vec3 forward {glm::normalize((m_trans->rot * Camera::forward) * glm::vec3{1.f, 0.f, 1.f})};
    glm::vec3 right {glm::normalize((m_trans->rot * Camera::right) * glm::vec3{1.f, 0.f, 1.f})};

    glm::vec3 vel {};

    if (state.keystates[GLFW_KEY_W]) {
        vel += forward;
    }
    if (state.keystates[GLFW_KEY_A]) {
        vel -= right;
    }
    if (state.keystates[GLFW_KEY_S]) {
        vel -= forward;
    }
    if (state.keystates[GLFW_KEY_D]) {
        vel += right;
    }
    if (state.keystates[GLFW_KEY_E]) {
        vel.y += 1;
    }
    if (state.keystates[GLFW_KEY_Q]) {
        vel.y -= 1;
    }

    if (glm::length(vel) >= 0.0001) {
        vel = glm::normalize(vel) * speed;
    }
    glm::quat yaw {glm::angleAxis(m_yaw, Camera::up)};
    glm::quat pitch {glm::angleAxis(m_pitch, Camera::right)};

    m_trans->rot = glm::normalize(yaw * pitch);
    m_trans->pos += vel * (float)state.delta;
}
