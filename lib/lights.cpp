#include <lights.h>
#include <transform.h>


REGISTER_COMPONENT(PointLight, PointLight::name)
REGISTER_COMPONENT1(DirectionalLight, DirectionalLight::name)
REGISTER_COMPONENT2(SpotLight, SpotLight::name)

void PointLight::bind(Shader& shader, int i) {
    glm::vec3 pos {};

    Transform* trans {owner()->get_component<Transform>()};
    if (trans) {
        pos = trans->pos;
    }

    std::string uniform_name {"point_lights["};
    uniform_name += (char)('0' + i);
    uniform_name += ']';

    shader.set_uniform(uniform_name + ".color", color);
    shader.set_uniformf(uniform_name + ".brightness", brightness);
    
    shader.set_uniformf(uniform_name + ".constant", constant);
    shader.set_uniformf(uniform_name + ".linear", linear);
    shader.set_uniformf(uniform_name + ".quadratic", quadratic);
    shader.set_uniform(uniform_name + ".position", pos);
}

void DirectionalLight::bind(Shader& shader, int i) {
    std::string uniform_name {"dir_lights["};
    uniform_name += (char)('0' + i);
    uniform_name += ']';

    shader.set_uniform(uniform_name + ".color", color);
    shader.set_uniformf(uniform_name + ".brightness", brightness);
    
    shader.set_uniform(uniform_name + ".direction", direction);
}

void SpotLight::bind(Shader& shader, int i) {
    glm::vec3 pos {};
    glm::vec3 dir {0.f, -1.f, 0.f};


    Transform* trans {owner()->get_component<Transform>()};
    if (trans) {
        pos = trans->pos;
        dir = dir * trans->rot;
    }

    std::string uniform_name {"spot_lights["};
    uniform_name += (char)('0' + i);
    uniform_name += ']';

    shader.set_uniform(uniform_name + ".color", color);
    shader.set_uniformf(uniform_name + ".brightness", brightness);
    
    shader.set_uniformf(uniform_name + ".inner_cutoff", glm::cos(inner_angle));
    shader.set_uniformf(uniform_name + ".outer_cutoff", glm::cos(outer_angle));

    shader.set_uniform(uniform_name + ".position", pos);
    shader.set_uniform(uniform_name + ".direction", dir);

}
