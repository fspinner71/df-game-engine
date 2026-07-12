#ifndef MESH_H
#define MESH_H
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 pos {};
    glm::vec3 normal {};
    glm::vec2 uv {};
};

class Mesh {
public:
    Mesh(std::vector<Vertex>& vertices, std::vector<GLuint>& indices);
    ~Mesh();
    Mesh(const Mesh& other);
    Mesh& operator=(const Mesh& other) = delete;

    static Mesh* capsule(float height, float radius, unsigned detail_horizontal=8, unsigned detail_vertical=6);

    const std::vector<Vertex>& vertices() const;
    const std::vector<GLuint>& indices() const;

    void draw() const;
private:
    std::vector<Vertex> m_vertices {};
    std::vector<GLuint> m_indices {};

    GLuint m_vao {};
    GLuint m_vbo {};
    GLuint m_ebo {};
};

#endif
