#ifndef MESH_RENDERER_H
#define MESH_RENDERER_H
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <material.h>
#include <assetmanager.h>

#include <transform.h>
#include <game_object.h>

class MeshRenderer : public Component {
public:
    MeshRenderer(const MeshRenderer& other);
    MeshRenderer() = default;

    void draw(glm::mat4 view, glm::mat4 proj, glm::mat4 current_space = glm::identity<glm::mat4>());

    int mesh {};
    int material {};

    std::span<const Field> get_fields() const override {return fields;}
    const std::string& get_name() const override {return name;} 

    static inline const std::string name {"Mesh Renderer"};
    static inline std::array<Field, 2> fields {
        Field{"Mesh", FieldType::MeshID, Field::offset_of(&MeshRenderer::mesh)},
        Field{"Material", FieldType::MaterialID, Field::offset_of(&MeshRenderer::material)}
    };
};


#endif
