#ifndef LIGHTS_H
#define LIGHTS_H

#include <game_object.h>

class Light : public Component {
public:
    glm::vec3 color {};
    float brightness {};

    virtual void bind(Shader& shader, int i) = 0;
};

class PointLight : public Light {
public:

    float constant {};
    float linear {};
    float quadratic {};

    void bind(Shader& shader, int i) override;

    std::span<const Field> get_fields() const override {return fields;}
    const std::string& get_name() const override {return name;} 

    static inline const std::string name {"Point Light"};
    static inline std::array<Field, 5> fields {
        Field{"Color", FieldType::Color3, Field::offset_of(&PointLight::color)},
        Field{"Brightness", FieldType::Float, Field::offset_of(&PointLight::brightness)},
        Field{"Constant", FieldType::Float, Field::offset_of(&PointLight::constant)},
        Field{"Linear", FieldType::Float, Field::offset_of(&PointLight::linear)},
        Field{"Quadratic", FieldType::Float, Field::offset_of(&PointLight::quadratic)},
    };
};

class DirectionalLight : public Light {
public:

    glm::vec3 direction {};

    void bind(Shader& shader, int i) override;

    std::span<const Field> get_fields() const override {return fields;}
    const std::string& get_name() const override {return name;} 

    static inline const std::string name {"Directional Light"};
    static inline std::array<Field, 3> fields {
        Field{"Color", FieldType::Color3, Field::offset_of(&DirectionalLight::color)},
        Field{"Brightness", FieldType::Float, Field::offset_of(&DirectionalLight::brightness)},
        Field{"Direction", FieldType::Vec3, Field::offset_of(&DirectionalLight::direction)},
    };
};

class SpotLight : public Light {
public:

    float inner_angle {};
    float outer_angle {};

    void bind(Shader& shader, int i) override;
    
    std::span<const Field> get_fields() const override {return fields;}
    const std::string& get_name() const override {return name;} 

    static inline const std::string name {"Spot Light"};
    static inline std::array<Field, 4> fields {
        Field{"Color", FieldType::Color3, Field::offset_of(&SpotLight::color)},
        Field{"Brightness", FieldType::Float, Field::offset_of(&SpotLight::brightness)},
        Field{"Inner Angle", FieldType::Float, Field::offset_of(&SpotLight::inner_angle)},
        Field{"Outer Angle", FieldType::Float, Field::offset_of(&SpotLight::outer_angle)},
    };
};

#endif
