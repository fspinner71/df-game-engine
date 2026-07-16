#include <physics_body.h>
#include <iostream>

REGISTER_COMPONENT(PhysicsBody, PhysicsBody::name)

bool PhysicsBody::start() {
    m_trans = owner()->get_component<Transform>();
    if (!m_trans) {
        std::cout << "PhysicsBody could not find Transform component" << std::endl;
        return false;
    }

    return true;
}

void PhysicsBody::physics_update(WindowState& state) {
    
    velocity.y -= 10 * (float)state.delta;

    m_trans->pos += velocity * (float)state.delta; 

}

void PhysicsBody::resolve(float depth, glm::vec3 normal) {
    glm::vec3 push {depth * normal};
    m_trans->pos += push;

    float vn = glm::dot(velocity, normal);

    if (vn < 0.f) {
        velocity -= normal * vn;
    }
}
