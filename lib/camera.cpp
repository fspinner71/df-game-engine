#include <camera.h>

REGISTER_COMPONENT(Camera, Camera::name)

void Camera::update(WindowState& state) { 
    m_projection = glm::perspective(fov, (float)state.width/(float)state.height, 0.1f, 100.f);
}

glm::mat4 Camera::get_projection() const {
    return m_projection;
}



