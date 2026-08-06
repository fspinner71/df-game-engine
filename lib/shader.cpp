#include <shader.h>

#include <iostream>
#include <fstream>
#include <sstream>

#include <glm/gtc/type_ptr.hpp>

Shader::Shader(const char* vertex_path, const char* fragment_path) 
: m_prog {glCreateProgram()} {
    int success {};
    char info[512] {};

    std::ifstream vertex_file {vertex_path};
    if (!vertex_file) {
        std::cout << "Could not open vertex shader file at " << vertex_path << std::endl;
    }

    std::ostringstream vertex_ss {};
    vertex_ss << vertex_file.rdbuf();

    std::string vertex_str {vertex_ss.str()};
    const char* vertex_source {vertex_str.c_str()};

    GLuint vertex_shader {glCreateShader(GL_VERTEX_SHADER)};
    glShaderSource(vertex_shader, 1, &vertex_source, nullptr);
    glCompileShader(vertex_shader);
 
    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertex_shader, 512, nullptr, info);
        std::cout << "Could not compile vertex shader: " << info << std::endl;
    }

    std::ifstream fragment_file {fragment_path};
    if (!fragment_file) {
        std::cout << "Could not open fragment shader file at " << fragment_path << std::endl;
    }

    std::ostringstream fragment_ss {};
    fragment_ss << fragment_file.rdbuf();

    std::string fragment_str {fragment_ss.str()};
    const char* fragment_source {fragment_str.c_str()};

    GLuint fragment_shader {glCreateShader(GL_FRAGMENT_SHADER)};
    glShaderSource(fragment_shader, 1, &fragment_source, nullptr);
    glCompileShader(fragment_shader);

    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragment_shader, 512, nullptr, info);
        std::cout << "Could not compile fragment shader: " << info << std::endl;
    }

    glAttachShader(m_prog, vertex_shader);
    glAttachShader(m_prog, fragment_shader);
    glLinkProgram(m_prog);

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    glGetProgramiv(m_prog, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(m_prog, 512, nullptr, info);
        std::cout << "Could not link shader program: " << info << std::endl;
    }

}

Shader::~Shader() {
    glDeleteProgram(m_prog);
}

void Shader::bind() const {
    glUseProgram(m_prog);
}

void Shader::unbind() const {
    glUseProgram(0);
}

GLint Shader::get_uniform(const std::string& name) {
    auto it {uniforms.find(name)};

    if (it != uniforms.end()) {
        return it->second;
    }

    GLint uniform {glGetUniformLocation(m_prog, name.c_str())};
    uniforms[name] = uniform;

    return uniform;
} 

void Shader::set_uniform(const std::string& name, const glm::mat4& mat) {
    GLint loc {get_uniform(name)};

    if (loc == -1) {
        return;
    }
    bind();
    glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(mat));
}
void Shader::set_uniform(const std::string& name, const glm::mat3& mat) {
    GLint loc {get_uniform(name)};

    if (loc == -1) {
        return;
    }
    bind();
    glUniformMatrix3fv(loc, 1, GL_FALSE, glm::value_ptr(mat));
}
void Shader::set_uniformf(const std::string& name, float a) {
    GLint loc {get_uniform(name)};
    
    if (loc == -1) {
        return;
    }
    bind();
    glUniform1f(loc, a);
}
void Shader::set_uniform(const std::string& name, int i) {
    GLint loc {get_uniform(name)};
    
    if (loc == -1) {
        return;
    }
    bind();
    glUniform1i(loc, i);
}

void Shader::set_uniform(const std::string& name, const glm::vec3& vec) {
    GLint loc {get_uniform(name)};
    
    if (loc == -1) {
        return;
    }
    bind();
    glUniform3f(loc, vec.x, vec.y, vec.z);
}
