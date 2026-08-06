#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <game_object.h>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

class Transform : public Component {
public:
    Transform();
    Transform(const Transform& other);
    Transform& operator=(const Transform& other);

    virtual void update(WindowState& state) override;

    const glm::mat4& matrix();

    glm::vec3 transform_point(const glm::vec3& p);
    const glm::mat4& world_matrix();

    glm::vec3 pos {};
    glm::quat rot {};
    glm::vec3 scale {};

    std::span<const Field> get_fields() const override {return fields;}
    const std::string& get_name() const override {return name;} 

    static inline const std::string name {"Transform"};
    static inline std::array<Field, 3> fields {
        Field{"Position", FieldType::Vec3, Field::offset_of(&Transform::pos)},
        Field{"Rotation", FieldType::Quat, Field::offset_of(&Transform::rot)},
        Field{"Scale", FieldType::Vec3, Field::offset_of(&Transform::scale)}
    };
private:
    glm::mat4 m_world_mat {};
    glm::mat4 m_local_mat {};
};

#endif
