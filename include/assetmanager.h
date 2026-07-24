#ifndef ASSETMANAGER_H
#define ASSETMANAGER_H

#include <string>
#include <unordered_map>

#include <texture.h>
#include <mesh.h>
#include <material.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

struct IDMaterial {
    int shader_id {-1};
    int diffuse_id {-1};
    int normal_id {-1};
    int roughness_id {-1};
    int metallic_id {-1};
};

class AssetManager {
public:
    AssetManager() = default;
    ~AssetManager();

    int add_mesh(Mesh* mesh, std::string name);
    int add_texture(Texture* tex, std::string name);

    int add_mesh(const char* path, std::string name);
    int add_texture(const char* path, std::string name);
    int add_material(IDMaterial mat, std::string name);
    int add_shader(const char* vertex_path, const char* fragment_path, std::string name);

    Mesh* get_mesh(std::string name);
    Texture* get_texture(std::string name);
    Shader* get_shader(std::string name);
    Material* get_material(std::string name);

    Mesh* get_mesh(int i);
    Texture* get_texture(int i);
    Shader* get_shader(int i);
    Material* get_material(int i);

    const std::unordered_map<std::string, int> mesh_ids() const;
    const std::unordered_map<std::string, int> texture_ids() const;
    const std::unordered_map<std::string, int> shader_ids() const;
    const std::unordered_map<std::string, int> material_ids() const;

    int get_mesh_id(std::string name);
    int get_texture_id(std::string name);
    int get_shader_id(std::string name);
    int get_material_id(std::string name);

    static AssetManager* get_active();
    static void set_active(AssetManager* active);

private:

    static AssetManager* m_active;

    std::vector<Mesh*> get_meshes(const char* path);
    void process_node(aiNode* node, const aiScene* scene, std::vector<Mesh*>& meshes);

    std::unordered_map<std::string, int> m_texture_ids {};
    std::unordered_map<std::string, int> m_mesh_ids {};
    std::unordered_map<std::string, int> m_shader_ids {};
    std::unordered_map<std::string, int> m_material_ids {};

    std::vector<Texture*> m_textures {};
    std::vector<Mesh*> m_meshes {};
    std::vector<Shader*> m_shaders {};
    std::vector<Material*> m_materials {};
};

#endif
