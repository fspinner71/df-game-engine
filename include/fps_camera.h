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
    FPSCameraController(float sensitivity = 1000); // speed in units per second, and sensitivity in radians per megapixel
    
    virtual bool start() override;
    virtual void update(WindowState& state) override;
    
    float sensitivity {};

    std::span<const Field> get_fields() const override {return fields;}
    const std::string& get_name() const override {return name;} 

    static inline const std::string name {"First Person Camera"};
    static inline std::array<Field, 1> fields {
        Field{"Sensitivity", FieldType::Float, Field::offset_of(&FPSCameraController::sensitivity)}
    };
private:

    float m_pitch {};
    float m_yaw {};

    Transform* m_trans {};
};

#endif
