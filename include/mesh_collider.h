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
    MeshCollider() = default;

    virtual Collision test(Collider* other) override;

    virtual bool start() override;
    virtual void update(WindowState& state) override;

    virtual Collision test_capsule(CapsuleCollider* other) override;
    virtual Collision test_mesh(MeshCollider* other) override;

    const std::vector<Triangle>& triangles() const;

    int mesh {};

    std::span<const Field> get_fields() const override {return fields;}
    const std::string& get_name() const override {return name;} 

    static inline const std::string name {"Mesh Collider"};
    static inline std::array<Field, 1> fields {
        Field{"Mesh", FieldType::MeshID, Field::offset_of(&MeshCollider::mesh)}
    };

private:
    std::vector<Triangle> m_tris {};
};

#endif
