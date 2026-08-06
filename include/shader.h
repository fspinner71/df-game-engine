#ifndef SHADER_H
#define SHADER_H

#include <unordered_map>
#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

class Shader {
public: 
    Shader(const char* vertex_path, const char* fragment_path);
    ~Shader();
    Shader(const Shader& other) = delete;
    Shader& operator=(const Shader& other) = delete;

    void bind() const;
    void unbind() const;

    void set_uniform(const std::string& name, const glm::mat4& mat);
    void set_uniform(const std::string& name, int i);
    void set_uniformf(const std::string& name, float a);
    void set_uniform(const std::string& name, const glm::vec3& vec);
    void set_uniform(const std::string& name, const glm::mat3& mat);
private:
    std::unordered_map<std::string, GLint> uniforms {};
    GLint get_uniform(const std::string& name);
    GLuint m_prog {};
};

#endif
