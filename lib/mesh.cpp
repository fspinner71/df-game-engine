#include <mesh.h>

#include <glm/gtc/constants.hpp>

#include <iostream>

Mesh::Mesh(std::vector<Vertex>& vertices, std::vector<GLuint>& indices)
: m_vertices {vertices}, m_indices{indices} {
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * m_vertices.size(), m_vertices.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &m_ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(GLuint) * m_indices.size(), m_indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

}

Mesh::Mesh(const Mesh& other)
: m_vertices{other.m_vertices}, m_indices{other.m_indices} {
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * m_vertices.size(), m_vertices.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &m_ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(GLuint) * m_indices.size(), m_indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
Mesh* Mesh::capsule(float height, float radius, unsigned detail_horizontal, unsigned detail_vertical) {
    if (detail_horizontal < 3) detail_horizontal = 3;
    if (detail_vertical < 2)   detail_vertical   = 2;

    std::vector<Vertex> vertices {};
    std::vector<GLuint> indices  {};

    vertices.push_back(Vertex{
        glm::vec3{0.f, height/2.f + radius, 0.f},
        glm::vec3{0.f, 1.f, 0.f}
    });

    for (unsigned i {1}; i < detail_vertical; ++i) {
        float phi {glm::half_pi<float>() * i / (detail_vertical - 1)};
        for (unsigned j {0}; j < detail_horizontal; ++j) {
            float theta {glm::two_pi<float>() * j / detail_horizontal};
            vertices.push_back(Vertex{
                glm::vec3{
                    radius * cos(theta) * sin(phi),
                    radius * cos(phi) + height/2.f,
                    radius * sin(theta) * sin(phi)
                },
                glm::vec3{
                    cos(theta) * sin(phi),
                    cos(phi),
                    sin(theta) * sin(phi)
                }
            });
        }
    }

    for (unsigned i {0}; i < detail_vertical - 1; ++i) {
        float phi {glm::half_pi<float>() + glm::half_pi<float>() * i / (detail_vertical - 1)};
        for (unsigned j {0}; j < detail_horizontal; ++j) {
            float theta {glm::two_pi<float>() * j / detail_horizontal};
            vertices.push_back(Vertex{
                glm::vec3{
                    radius * cos(theta) * sin(phi),
                    radius * cos(phi) - height/2.f,
                    radius * sin(theta) * sin(phi)
                },
                glm::vec3{
                    cos(theta) * sin(phi),
                    cos(phi),
                    sin(theta) * sin(phi)
                }
            });
        }
    }

    vertices.push_back(Vertex{
        glm::vec3{0.f, -height/2.f - radius, 0.f},
        glm::vec3{0.f, -1.f, 0.f}
    });

    unsigned total_rings = 2 * (detail_vertical - 1);
    unsigned bottom = 1 + total_rings * detail_horizontal;

    auto ring_index = [&](unsigned ring, unsigned j) -> unsigned {
        return 1 + ring * detail_horizontal + (j % detail_horizontal);
    };

    for (unsigned j {0}; j < detail_horizontal; ++j) {
        indices.push_back(0);
        indices.push_back(ring_index(0, j + 1));
        indices.push_back(ring_index(0, j));
    }

    for (unsigned i {0}; i < total_rings - 1; ++i) {
        for (unsigned j {0}; j < detail_horizontal; ++j) {
            unsigned a = ring_index(i,     j);
            unsigned b = ring_index(i,     j + 1);
            unsigned c = ring_index(i + 1, j);
            unsigned d = ring_index(i + 1, j + 1);

            indices.push_back(a);
            indices.push_back(b);
            indices.push_back(d);

            indices.push_back(a);
            indices.push_back(d);
            indices.push_back(c);
        }
    }

    for (unsigned j {0}; j < detail_horizontal; ++j) {
        indices.push_back(bottom);
        indices.push_back(ring_index(total_rings - 1, j));
        indices.push_back(ring_index(total_rings - 1, j + 1));
    }

    return new Mesh(vertices, indices);
}

const std::vector<Vertex>& Mesh::vertices() const {
    return m_vertices;
}

const std::vector<GLuint>& Mesh::indices() const {
    return m_indices;
}

Mesh::~Mesh() {
    glDeleteVertexArrays(1, &m_vao);
    glDeleteBuffers(1, &m_vbo);
    glDeleteBuffers(1, &m_ebo);
}

void Mesh::draw() const {
    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, m_indices.size(), GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}


