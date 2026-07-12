#ifndef CAMERA_H
#define CAMERA_H

#include <game_object.h>

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera : public Component {
public:
    constexpr static glm::vec3 up {0.f, 1.f, 0.f};
    constexpr static glm::vec3 right {1.f, 0.f, 0.f};
    constexpr static glm::vec3 forward {0.f, 0.f, -1.f};

    Camera(float fov, float aspect);

    glm::mat4 get_projection() const;

    float fov {};
    float aspect_ratio {};
 
    void update(double delta, WindowState& state);

    std::span<const Field> get_fields() const override {return fields;}
    static inline std::array<Field, 2> fields {
        Field{"FOV", FieldType::Float, Field::offset_of(&Camera::fov)},
        Field{"Aspect Ratio", FieldType::Float, Field::offset_of(&Camera::aspect_ratio)}
    };
    
private:
    glm::mat4 m_projection {};

};

#endif
