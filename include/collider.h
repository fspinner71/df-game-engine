#ifndef COLLIDER_H
#define COLLIDER_H

#include <game_object.h>
#include <transform.h>
#include <physics_body.h>

#include <glm/glm.hpp>

class CapsuleCollider;
class MeshCollider;

struct Collision {
    bool collided {};
    float depth {};
    glm::vec3 normal {};
};

class Collider : public Component {
public:
    virtual Collision test(Collider* other) = 0;

    virtual bool start() override; 

    Transform* transform();
    
    virtual Collision test_capsule(CapsuleCollider* other) {return Collision{};};
    virtual Collision test_mesh(MeshCollider* other) {return Collision{};};
private:
    Transform* m_trans {};
};

#endif
