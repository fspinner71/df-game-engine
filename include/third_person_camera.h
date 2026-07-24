#ifndef THIRD_PERSON_CAMERA_H
#define THIRD_PERSON_CAMERA_H

#include <game_object.h>
#include <transform.h>
#include <camera.h>
#include <character_controller.h>

class ThirdPersonCameraController : public Component {
public:
    ThirdPersonCameraController() = default;

    virtual bool start() override;
    virtual void update(WindowState& state) override;

    float sensitivity {};
    float distance {};
    int target {};

    std::span<const Field> get_fields() const override {return fields;}
    const std::string& get_name() const override {return name;} 

    static inline const std::string name {"Third Person Camera"};
    static inline std::array<Field, 3> fields {
        Field{"Sensitivity", FieldType::Float, Field::offset_of(&ThirdPersonCameraController::sensitivity)},
        Field{"Distance", FieldType::Float, Field::offset_of(&ThirdPersonCameraController::distance)},
        Field{"Target", FieldType::GameObjectID, Field::offset_of(&ThirdPersonCameraController::target)}
    };
private:
    float m_pitch {};
    float m_yaw {};

    Transform* m_trans {};

private:
    bool m_locked {};
};

#endif
