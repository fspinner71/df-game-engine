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

    float speed {};
    float jump_vel {};
    float rot_speed {};

    std::span<const Field> get_fields() const override {return fields;}
    static inline std::array<Field, 3> fields {
        Field{"Speed", FieldType::Float, Field::offset_of(&CharacterController::speed)},
        Field{"Jump Velocity", FieldType::Float, Field::offset_of(&CharacterController::jump_vel)},
        Field{"Rotation Speed", FieldType::Float, Field::offset_of(&CharacterController::rot_speed)}
    };
private:

    Transform* m_trans {};
    PhysicsBody* m_phys {};
};

#endif
