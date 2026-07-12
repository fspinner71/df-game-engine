#ifndef CAPSULE_COLLIDER_H
#define CAPSULE_COLLIDER_H

#include <collider.h>

class CapsuleCollider : public Collider {
public:
    CapsuleCollider(float height, float radius);

    virtual Collision test(Collider* other) override;

    virtual Collision test_capsule(CapsuleCollider* other) override;
    virtual Collision test_mesh(MeshCollider* other) override;

    float height {};
    float radius {};
};

#endif
