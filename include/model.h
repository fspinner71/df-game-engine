#ifndef MODEL_H
#define MODEL_H

#include <vector>
#include <unordered_map>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <material.h>
#include <assetmanager.h>

#include <transform.h>
#include <game_object.h>

class MeshRenderer {
public:
    MeshRenderer(const MeshRenderer& other);
    MeshRenderer(Mesh* mesh, Material mat);
    
    void mesh(Mesh* mesh);
    void material(Material mat);

    Material& material();
    Mesh* mesh() const;

    void draw(glm::mat4 view, glm::mat4 proj);
private:
    Mesh* m_mesh {};
    Material m_material;
};

class Model : public Component {
public:
    Model(std::vector<std::pair<std::string, std::pair<Mesh*, Material>>> meshes = {});
    bool add_mesh(Mesh* mesh, Material mat, std::string name); 

    Transform* offset();

    void draw(glm::mat4 view, glm::mat4 proj, glm::mat4 current_space=glm::identity<glm::mat4>());
    std::unordered_map<std::string, MeshRenderer>& meshes();
private:
    Transform m_offset {};
    std::unordered_map<std::string, MeshRenderer> m_meshes {};
};

#endif
