#include <camera.h>

Camera::Camera(float fov, float aspect)
: fov{fov}, aspect_ratio{aspect}, m_projection{glm::perspective(fov, aspect, 0.1f, 100.f)} {

}

void Camera::update(double delta, WindowState& state) { 
    m_projection = glm::perspective(fov, aspect_ratio, 0.1f, 100.f);
}

glm::mat4 Camera::get_projection() const {
    return m_projection;
}



