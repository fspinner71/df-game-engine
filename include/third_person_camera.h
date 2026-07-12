#ifndef THIRD_PERSON_CAMERA_H
#define THIRD_PERSON_CAMERA_H

#include <game_object.h>
#include <transform.h>
#include <camera.h>
#include <character_controller.h>

class ThirdPersonCameraController : public Component {
public:
    ThirdPersonCameraController(GameObject* target, glm::vec3 offset =  glm::vec3{0.f, 0.f, 0.f}, float sensitivity = 500, float distance = 1);

    virtual bool start() override;
    virtual void update(WindowState& state) override;
private:
    GameObject* m_target {};
    glm::vec3 m_offset {};

    float m_sensitivity {};

    float m_pitch {};
    float m_yaw {};

    float m_distance {};

    Transform* m_trans {};
};

#endif
