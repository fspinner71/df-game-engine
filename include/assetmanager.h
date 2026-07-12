#ifndef ASSETMANAGER_H
#define ASSETMANAGER_H

#include <string>
#include <unordered_map>

#include <texture.h>
#include <mesh.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class AssetManager {
public:
    AssetManager() = default;
    ~AssetManager();

    unsigned add_texture(Texture* texture, std::string name);
    unsigned add_mesh(Mesh* mesh, std::string name);

    unsigned add_mesh(const char* path, std::string name);
    unsigned add_texture(const char* path, std::string name);

    Mesh* get_mesh(std::string name);
    Texture* get_texture(std::string name);
    Mesh* get_mesh(unsigned i);
    Texture* get_texture(unsigned i);

    unsigned get_mesh_id(std::string name);
    unsigned get_texture_id(std::string name);
private:

    std::vector<Mesh*> get_meshes(const char* path);
    void process_node(aiNode* node, const aiScene* scene, std::vector<Mesh*>& meshes);

    std::unordered_map<std::string, unsigned> m_texture_ids {};
    std::unordered_map<std::string, unsigned> m_mesh_ids {};

    std::vector<Texture*> m_textures {};
    std::vector<Mesh*> m_meshes {};
};

#endif
