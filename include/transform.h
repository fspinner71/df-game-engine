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

    glm::mat4 matrix();

    glm::vec3 transform_point(const glm::vec3& p);

    glm::vec3 pos {};
    glm::quat rot {};
    glm::vec3 scale {};
};

#endif
