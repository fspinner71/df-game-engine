#ifndef DEV_CAMERA_H
#define DEV_CAMERA_H
#include <game_object.h>

#include <camera.h>
#include <transform.h>
#include <character_controller.h>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

class DevCameraController : public Component {
public:
    DevCameraController(float sensitivity = 1000, float speed = 5); // speed in units per second, and sensitivity in radians per megapixel
    
    virtual bool start() override;
    virtual void update(WindowState& state) override;
    
    float sensitivity {};
    float speed {};

    std::span<const Field> get_fields() const override {return fields;}
    const std::string& get_name() const override {return name;} 

    static inline const std::string name {"Developer Camera"};
    static inline std::array<Field, 2> fields {
        Field{"Sensitivity", FieldType::Float, Field::offset_of(&DevCameraController::sensitivity)},
        Field{"Speed",  FieldType::Float, Field::offset_of(&DevCameraController::speed)}
    };
private:

    bool m_locked {};

    float m_pitch {};
    float m_yaw {};

    Transform* m_trans {};
};

#endif
