#include <mesh_collider.h>
#include <capsule_collider.h>
#include <assetmanager.h>

#include <transform.h>

MeshCollider::MeshCollider(int mesh)
: mesh{mesh} {
    
}

bool MeshCollider::start() {
    if (!Collider::start()) {
        return false;
    }

    Mesh* mesh_obj {AssetManager::get_active()->get_mesh(mesh)};

    if (!mesh_obj) {
        return false;
    }

    const std::vector<Vertex>& vertices {mesh_obj->vertices()}; 
    const std::vector<GLuint>& indices {mesh_obj->indices()};

    Transform* trans {owner()->get_component<Transform>()};

    for (unsigned i {0}; i < indices.size(); i += 3) {
        if (trans) {
            m_tris.push_back(Triangle{
                transform()->transform_point(vertices[indices[i]].pos),
                transform()->transform_point(vertices[indices[i + 1]].pos),
                transform()->transform_point(vertices[indices[i + 2]].pos)
            });
        } else {
            m_tris.push_back(Triangle{
                vertices[indices[i]].pos,
                vertices[indices[i + 1]].pos,
                vertices[indices[i + 2]].pos
            });
        }

    }

    return true;
}

const std::vector<Triangle>& MeshCollider::triangles() const {
    return m_tris;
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
