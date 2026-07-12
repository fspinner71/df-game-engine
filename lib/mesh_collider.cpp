#include <mesh_collider.h>
#include <capsule_collider.h>

MeshCollider::MeshCollider(Mesh* mesh)
: m_mesh{mesh} {
    
}

bool MeshCollider::start() {
    if (!Collider::start()) {
        return false;
    }

    const std::vector<Vertex>& vertices {m_mesh->vertices()}; 
    const std::vector<GLuint>& indices {m_mesh->indices()};

    for (unsigned i {0}; i < indices.size(); i += 3) {
        m_tris.push_back(Triangle{
            transform()->transform_point(m_offset.transform_point(vertices[indices[i]].pos)),
            transform()->transform_point(m_offset.transform_point(vertices[indices[i + 1]].pos)),
            transform()->transform_point(m_offset.transform_point(vertices[indices[i + 2]].pos))
        });
    }

    return true;
}

const std::vector<Triangle>& MeshCollider::triangles() const {
    return m_tris;
}

Transform* MeshCollider::offset() {
    return &m_offset;
}

Collision MeshCollider::test(Collider* other) {
    return other->test_mesh(this);
}

Collision MeshCollider::test_capsule(CapsuleCollider* other) {
    //Collision collision {other->test_mesh(this)};
    //collision.normal *= -1;
    //return collision;
    return {};
}

Collision MeshCollider::test_mesh(MeshCollider* other) {
    return {};
}
