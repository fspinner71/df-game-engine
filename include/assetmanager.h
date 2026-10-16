#ifndef ASSETMANAGER_H
#define ASSETMANAGER_H

#include <string>
#include <unordered_map>


#include <shader.h>
#include <texture.h>
#include <mesh.h>
#include <material.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class AssetManager {
public:
    AssetManager();
    ~AssetManager();

    int add_mesh(Mesh* mesh, const std::string& name, int id);
    int add_texture(Texture* tex, const std::string& name, int id);

    int add_mesh(const std::string& path, const std::string& name, int id);
    int add_texture(const std::string& path, const std::string& name, int id);
    int add_material(int diffuse_id, int normal_id, int roughness_id, int metallic_id, const std::string& name, int id);

    Mesh* get_mesh(const std::string& name);
    Texture* get_texture(const std::string& name);
    Material* get_material(const std::string& name);

    Mesh* get_mesh(int i);
    Texture* get_texture(int i);
    Material* get_material(int i);

    const std::unordered_map<std::string, int> mesh_ids() const;
    const std::unordered_map<std::string, int> texture_ids() const;
    const std::unordered_map<std::string, int> material_ids() const;

    const std::string& get_mesh_path(int i) const;
    const std::string& get_texture_path(int i) const;

    int get_mesh_id(const std::string& name);
    int get_texture_id(const std::string& name);
    int get_material_id(const std::string& name);

    Shader& get_shader_3d();


private:

    Shader m_shader_3d;

    std::vector<Mesh*> get_meshes(const std::string& path);
    void process_node(aiNode* node, const aiScene* scene, std::vector<Mesh*>& meshes);

    std::unordered_map<std::string, int> m_texture_ids {};
    std::unordered_map<std::string, int> m_mesh_ids {};
    std::unordered_map<std::string, int> m_material_ids {};

    std::unordered_map<int, Texture*> m_textures {};
    std::unordered_map<int, Mesh*> m_meshes {};
    std::unordered_map<int, Material*> m_materials {};

    std::unordered_map<int, std::string> m_mesh_paths {};
    std::unordered_map<int, std::string> m_texture_paths {};

    static std::unordered_map<std::string, int> m_mesh_path_freq;
    static std::unordered_map<std::string, int> m_texture_path_freq;
    static std::unordered_map<std::string, Mesh*> m_path_mesh;
    static std::unordered_map<std::string, Texture*> m_path_texture;
    
    //std::unordered_map<int, std::pair<std::string, Texture*>> m_textures {};
    
};

#endif
