#include <capsule_collider.h>
#include <mesh_collider.h>
#include <math_helper.h>

REGISTER_COMPONENT(CapsuleCollider, CapsuleCollider::name)

Collision CapsuleCollider::test(Collider* other) {
    Collision c {other->test_capsule(this)};
    c.normal = -c.normal;
    return c;
}

#include <iostream>
Collision CapsuleCollider::test_mesh(MeshCollider* other) {
    const std::vector<Triangle>& tris {other->triangles()};

    Transform* trans {transform()};

    glm::vec3 p {trans->transform_point(glm::vec3{0.f, height/2, 0.f})};
    glm::vec3 q {trans->transform_point(glm::vec3{0.f, -height/2, 0.f})};

    Collision deepest {};

    for (const Triangle& tri : tris) {
        std::pair<glm::vec3, glm::vec3> closest {find_closest_segment_triangle(p, q, tri.a, tri.b, tri.c)};

        glm::vec3 dir {closest.first - closest.second};
        float distance {glm::length(dir)};
        if (distance < radius && radius - distance > deepest.depth) {
            deepest.collided = true;
            deepest.depth = radius - distance;
            deepest.normal = glm::normalize(dir);
        }
    }

    return deepest;
}

Collision CapsuleCollider::test_capsule(CapsuleCollider* other) {

    return {};
}
