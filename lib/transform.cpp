#include <transform.h>
#include <glm/gtc/matrix_transform.hpp>

REGISTER_COMPONENT(Transform, Transform::name)

Transform::Transform()
: Component(), pos{0.f, 0.f, 0.f}, rot{glm::identity<glm::quat>()}, scale{1.f, 1.f, 1.f} {

}

Transform::Transform(const Transform& other)
: Component(), pos{other.pos}, rot{other.rot}, scale{other.scale} {
}

void Transform::update(WindowState& state) {
    rot = glm::normalize(rot);
}

Transform& Transform::operator=(const Transform& other) {
    if (&other == this) {
        return *this;
    }

    pos = other.pos;
    rot = other.rot;
    scale = other.scale;

    return *this;
}

glm::vec3 Transform::transform_point(const glm::vec3& p) {
    return glm::vec3(matrix() * glm::vec4(p, 1.f));
}

glm::mat4 Transform::matrix() {
    glm::mat4 matrix {glm::identity<glm::mat4>()};
    matrix = glm::translate(matrix, pos);
    matrix = matrix * glm::mat4_cast(rot);
    matrix = glm::scale(matrix, scale);

    return matrix;
}


