#ifndef CAPSULE_COLLIDER_H
#define CAPSULE_COLLIDER_H

#include <collider.h>

class CapsuleCollider : public Collider {
public:
    CapsuleCollider() = default;

    virtual Collision test(Collider* other) override;

    virtual Collision test_capsule(CapsuleCollider* other) override;
    virtual Collision test_mesh(MeshCollider* other) override;

    float height {};
    float radius {};

    std::span<const Field> get_fields() const override {return fields;}    
    const std::string& get_name() const override {return name;} 

    static inline const std::string name {"Capsule Collider"};
    static inline std::array<Field, 2> fields {
        Field{"Height", FieldType::Float, Field::offset_of(&CapsuleCollider::height)},
        Field{"Radius", FieldType::Float, Field::offset_of(&CapsuleCollider::radius)}
    };
};

#endif
