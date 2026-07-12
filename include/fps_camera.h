#ifndef FPS_CAMERA_H
#define FPS_CAMERA_H

#include <game_object.h>

#include <camera.h>
#include <transform.h>
#include <character_controller.h>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

class FPSCameraController : public Component {
public:
    FPSCameraController(float sensitivity = 500); // speed in units per second, and sensitivity in radians per megapixel
    
    virtual bool start() override;
    virtual void update(WindowState& state) override;
private:
    float m_sensitivity {};

    float m_pitch {};
    float m_yaw {};

    Transform* m_trans {};
};

#endif
