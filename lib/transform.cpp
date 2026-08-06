#include <transform.h>
#include <glm/gtc/matrix_transform.hpp>
#include <scene.h>

REGISTER_COMPONENT(Transform, Transform::name)

Transform::Transform()
: Component(), pos{0.f, 0.f, 0.f}, rot{glm::identity<glm::quat>()}, scale{1.f, 1.f, 1.f} {

}

Transform::Transform(const Transform& other)
: Component(), pos{other.pos}, rot{other.rot}, scale{other.scale} {
}

void Transform::update(WindowState& state) {
    Scene* scene {Scene::get_active()};
    rot = glm::normalize(rot);

    m_local_mat = glm::identity<glm::mat4>();
    m_local_mat = glm::translate(m_local_mat, pos);
    m_local_mat = m_local_mat * glm::mat4_cast(rot);
    m_local_mat = glm::scale(m_local_mat, scale);

    m_world_mat = m_local_mat;
    int parent_id {owner()->parent()};
    if (parent_id != 0) {
        Transform* trans {scene->get_obj(parent_id)->get_component<Transform>()};
        if (trans) {
            m_world_mat = trans->world_matrix() * m_world_mat;
        }
    }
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
    return glm::vec3(m_world_mat * glm::vec4(p, 1.f));
}

const glm::mat4& Transform::matrix() {
    
    return m_local_mat;
}

const glm::mat4& Transform::world_matrix() {
    return m_world_mat;
}

