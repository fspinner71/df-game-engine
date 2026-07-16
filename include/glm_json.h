#ifndef GLM_JSON_H
#define GLM_JSON_H

#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace nlohmann {

template<>
struct adl_serializer<glm::vec2> {
    static void to_json(json& j, const glm::vec2& v) {
        j = {v.x, v.y};
    }
    static void from_json(const json& j, glm::vec2& v) {
        v.x = j.at(0).get<float>();
        v.y = j.at(1).get<float>();
    }
};

template<>
struct adl_serializer<glm::vec3> {
    static void to_json(json& j, const glm::vec3& v) {
        j = {v.x, v.y, v.z};
    }
    static void from_json(const json& j, glm::vec3& v) {
        v.x = j.at(0).get<float>();
        v.y = j.at(1).get<float>();
        v.z = j.at(2).get<float>();
    }

};

template<>
struct adl_serializer<glm::vec4> {
    static void to_json(json& j, const glm::vec4& v) {
        j = {v.x, v.y, v.z, v.w};
    }
    static void from_json(const json& j, glm::vec4& v) {
        v.x = j.at(0).get<float>();
        v.y = j.at(1).get<float>();
        v.z = j.at(2).get<float>();
        v.w = j.at(3).get<float>();
    }
};

template<>
struct adl_serializer<glm::quat> {
    static void to_json(json& j, const glm::quat& v) {
        j = {v.x, v.y, v.z, v.w};
    }
    static void from_json(const json& j, glm::quat& v) {
        v.x = j.at(0).get<float>();
        v.y = j.at(1).get<float>();
        v.z = j.at(2).get<float>();
        v.w = j.at(3).get<float>();
    }
};

};

#endif
