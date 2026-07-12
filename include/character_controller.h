#ifndef CHARACTER_CONTROLLER_H
#define CHARACTER_CONTROLLER_H

#include <game_object.h>
#include <transform.h>
#include <camera.h>
#include <physics_body.h>

#include <glm/glm.hpp>

class CharacterController : public Component {
public:
    CharacterController(float speed, float jump_vel, float rot_speed = 10.f);

    virtual bool start() override;

    virtual void update(WindowState& state) override;
private:
    float m_speed {};
    float m_jump_vel {};
    float m_rot_speed {};

    Transform* m_trans {};
    PhysicsBody* m_phys {};
};

#endif
