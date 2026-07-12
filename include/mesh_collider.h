#ifndef MESH_COLLIDER_H
#define MESH_COLLIDER_H
#include <vector>

#include <collider.h>
#include <mesh.h>

struct Triangle {
    glm::vec3 a {};
    glm::vec3 b {};
    glm::vec3 c {};
};

class MeshCollider : public Collider {
public:
    MeshCollider(Mesh* mesh);

    virtual Collision test(Collider* other) override;

    virtual bool start() override;

    Transform* offset();

    virtual Collision test_capsule(CapsuleCollider* other) override;
    virtual Collision test_mesh(MeshCollider* other) override;

    const std::vector<Triangle>& triangles() const;

private:
    Mesh* m_mesh {};
    std::vector<Triangle> m_tris {};
    Transform m_offset {};
};

#endif
