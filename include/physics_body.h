#ifndef PHYSICS_BODY_H
#define PHYSICS_BODY_H

#include <game_object.h>
#include <transform.h>

#include <glm/glm.hpp>

class PhysicsBody : public Component {
public:
    glm::vec3 velocity {};

    void resolve(float depth, glm::vec3 normal);

    virtual bool start() override;
    virtual void physics_update(WindowState& state) override;
    //virtual void update(WindowState& state) override;


    std::span<const Field> get_fields() const override {return fields;}
    const std::string& get_name() const override {return name;} 

    static inline const std::string name {"Physics Body"};
    static inline std::array<Field, 0> fields {};
private:
    Transform* m_trans {};
};

#endif
