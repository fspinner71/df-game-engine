#include <camera.h>

Camera::Camera(float fov, float aspect)
: m_projection{glm::perspective(fov, aspect, 0.1f, 100.f)} {

}

void Camera::update(double delta, WindowState& state) { 

}

glm::mat4 Camera::get_projection() const {
    return m_projection;
}

void Camera::fov(float fov) {
    m_fov = fov;
    m_projection = glm::perspective(m_fov, m_aspect, 0.1f, 100.f);
}
float Camera::fov() {
    return m_fov;
}
void Camera::aspect(float aspect) {
    m_aspect = aspect;
    m_projection = glm::perspective(m_fov, m_aspect, 0.1f, 100.f);
}
float Camera::aspect() {
    return m_aspect;
}
