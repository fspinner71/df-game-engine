#include <collider.h>
#include <iostream>

bool Collider::start() {
    m_trans = owner()->get_component<Transform>();
    if (!m_trans) {
        std::cout << "Collider could not find Transform component" << std::endl;
        return false;
    }

    return true;
}

Transform* Collider::transform() {
    return m_trans;
}
