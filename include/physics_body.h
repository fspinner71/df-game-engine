#ifndef PHYSICS_BODY_H
#define PHYSICS_BODY_H

#include <game_object.h>
#include <transform.h>

#include <glm/glm.hpp>

class PhysicsBody : public Component {
public:
    glm::vec3 velocity {};

    void resolve(float depth, glm::vec3 normal);

    virtual bool start() override;
    virtual void physics_update(WindowState& state) override;
    //virtual void update(WindowState& state) override;
private:
    Transform* m_trans {};
};

#endif
