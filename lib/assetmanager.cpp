#include <assetmanager.h>

#include <iostream>

std::unordered_map<std::string, int> AssetManager::m_mesh_path_freq {};
std::unordered_map<std::string, int> AssetManager::m_texture_path_freq {};
std::unordered_map<std::string, Mesh*> AssetManager::m_path_mesh {};
std::unordered_map<std::string, Texture*> AssetManager::m_path_texture {};

AssetManager::AssetManager()
: m_shader_3d("assets/shaders/default.vert", "assets/shaders/default.frag") {

}

AssetManager::~AssetManager() {
    for (auto& pair : m_textures) {
        if (m_texture_paths.contains(pair.first)) {
            if (--m_texture_path_freq[m_texture_paths[pair.first]] == 0) {
                delete pair.second;
                m_path_texture.erase(m_texture_paths[pair.first]);
            }
        }
    }
    for (auto& pair : m_meshes) {
        if (m_mesh_paths.contains(pair.first)) {
            if (--m_mesh_path_freq[m_mesh_paths[pair.first]] == 0) {
                delete pair.second;
                m_path_mesh.erase(m_mesh_paths[pair.first]);
            }
        }

    }
    for (auto& pair : m_materials) {
        delete pair.second;
    }
}

Shader& AssetManager::get_shader_3d() {
    return m_shader_3d;
}

int AssetManager::add_texture(Texture* texture, const std::string& name, int id) {
    if (m_texture_ids.contains(name)) {
        std::cout << "Texture " << name << " already exists" << std::endl;
        return -1;
    }
    if (m_textures.contains(id)) {
        std::cout << "Texture ID " << id << " already exists" << std::endl;
        return -1;
    }

    m_texture_ids[name] = id;
    m_textures[id] = texture;

    return id;
}

int AssetManager::add_mesh(Mesh* mesh, const std::string& name, int id) {
    if (m_mesh_ids.contains(name)) {
        std::cout << "Mesh " << name << "already exists" << std::endl;
        return -1;
    }
    if (m_meshes.contains(id)) {
        std::cout << "Mesh ID " << id << " already exists" << std::endl;
        return -1;
    }

    m_mesh_ids[name] = id;
    m_meshes[id] = mesh;

    return id;
}

int AssetManager::add_mesh(const std::string& path, const std::string& name, int id) {
    if (m_mesh_ids.contains(name)) {
        std::cout << "Mesh " << name << "already exists" << std::endl;

        return -1;
    }
    if (m_meshes.contains(id)) {
        std::cout << "Mesh ID " << name << " already exists" << std::endl;

        return -1;
    }
    if (m_path_mesh.contains(path)) {
        m_mesh_path_freq[path]++;
        m_mesh_ids[name] = id;
        m_meshes[id] = m_path_mesh[path];
        m_mesh_paths[id] = path;
        return id;
    }
    std::vector<Mesh*> meshes {get_meshes(path)};

    if (meshes.size() == 0) {
        return -1;
    }

    m_mesh_ids[name] = id;
    m_meshes[id] = meshes[0];

    m_mesh_paths[id] = path;
    m_mesh_path_freq[path]++;
    m_path_mesh[path] = meshes[0];

    for (int i {1}; i < meshes.size(); ++i) {
        delete meshes[i];
    }
    return id;

//    unsigned pos {static_cast<unsigned>(m_meshes.size())};
    
//    for (unsigned i {0}; i < meshes.size(); ++i) {
//        std::string new_name {name + "_" + std::to_string(i)};
//        if (m_mesh_ids.contains(new_name)) {
//            std::cout << "Warn: mesh " << new_name << "already exists" << std::endl;
//            delete meshes[i];
//            continue;
//        }
//        m_mesh_ids[new_name] = m_meshes.size();
//        m_meshes.push_back(meshes[i]);
//    } 
//
//    return pos;
}

int AssetManager::add_texture(const std::string& path, const std::string& name, int id) {
    if (m_texture_ids.contains(name)) {
        std::cout << "Texture " << name << " already exists" << std::endl;
        return -1;
    }
    if (m_textures.contains(id)) {
        std::cout << "Texture ID " << id << " already exists" << std::endl;
        return -1;
    }

    if (m_path_texture.contains(path)) {
        m_texture_path_freq[path]++;
        m_texture_ids[name] = id;
        m_textures[id] = m_path_texture[path];
        m_texture_paths[id] = path;
        return id;
    }

    m_texture_ids[name] = id;
    m_textures[id] = new Texture(path);

    m_texture_paths[id] = path;
    m_texture_path_freq[path]++;
    m_path_texture[path] = m_textures[id];

    return id;
}


int AssetManager::add_material(int diffuse_id, int normal_id, int roughness_id, int metallic_id, const std::string& name, int id) {
    if (m_material_ids.contains(name)) {
        std::cout << "Material " << name << " already exists" << std::endl;
        return -1;
    }
    if (m_materials.contains(id)) {
        std::cout << "Material ID " << id << " already exists" << std::endl; 
        return -1;
    }

    m_material_ids[name] = id;
    m_materials[id] = new Material(
                diffuse_id,
                normal_id,
                roughness_id,
                metallic_id
    );

    return id;
}

const std::string& AssetManager::get_mesh_path(int i) const {
    if (!m_mesh_paths.contains(i)) {
        throw std::out_of_range("Mesh ID doesn't exist");
    }
    return m_mesh_paths.at(i);
}

const std::string& AssetManager::get_texture_path(int i) const {
    if (!m_texture_paths.contains(i)) {
        throw std::out_of_range("Texture ID doesn't exist");
    }
    return m_texture_paths.at(i);
}

std::vector<Mesh*> AssetManager::get_meshes(const std::string& path) {
    std::vector<Mesh*> meshes {};
    Assimp::Importer import {};
    const aiScene* scene {import.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals | aiProcess_OptimizeMeshes)};

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cout << "Failed to load " << path << std::endl;
        return meshes;
    }

    process_node(scene->mRootNode, scene, meshes);

    return meshes;
}


void AssetManager::process_node(aiNode* node, const aiScene* scene, std::vector<Mesh*>& meshes) {
    for (unsigned i {0}; i < node->mNumMeshes; ++i) {
        aiMesh* mesh {scene->mMeshes[node->mMeshes[i]]};
        
        std::vector<Vertex> vertices {};
        std::vector<GLuint> indices {};

        vertices.reserve(mesh->mNumVertices);
        indices.reserve(mesh->mNumFaces * 3);

        glm::vec3 avg_pos {};

        for (unsigned j {0}; j < mesh->mNumVertices; ++j) {
            Vertex v {};
            v.pos = {mesh->mVertices[j].x, mesh->mVertices[j].y, mesh->mVertices[j].z};
            v.normal = {mesh->mNormals[j].x, mesh->mNormals[j].y, mesh->mNormals[j].z};

            v.normal = glm::normalize(v.normal);

            avg_pos += v.pos;

            if (mesh->mTextureCoords[0]) {
                v.uv = {mesh->mTextureCoords[0][j].x, mesh->mTextureCoords[0][j].y};
            }

            vertices.push_back(v); 
        }

        avg_pos /= mesh->mNumVertices;

        for (Vertex& v : vertices) {
            v.pos -= avg_pos;
        }

        for (unsigned j {0}; j < mesh->mNumFaces; j++) {
            aiFace face {mesh->mFaces[j]};
            for (unsigned k {0}; k < face.mNumIndices; ++k) {
                indices.push_back(face.mIndices[k]);
            }
        }

        meshes.push_back(new Mesh(vertices, indices));
    }

    for (unsigned i {0}; i < node->mNumChildren; ++i) {
        process_node(node->mChildren[i], scene, meshes);
    }
}

Mesh* AssetManager::get_mesh(const std::string& name) {
    if (!m_mesh_ids.contains(name)) {
        std::cout << "Mesh " << name << " not found" << std::endl;
        return nullptr;
    } 
    
    return m_meshes[m_mesh_ids[name]];
}


Texture* AssetManager::get_texture(const std::string& name) {
    if (!m_texture_ids.contains(name)) {
        std::cout << "Texture " << name << " not found" << std::endl;
        return nullptr;
    } 

    return m_textures[m_texture_ids[name]];
}



Material* AssetManager::get_material(const std::string& name) {
    if (!m_material_ids.contains(name)) {
        std::cout << "Material " << name << " not found" << std::endl;
        return nullptr;
    } 

    return m_materials[m_material_ids[name]];
}

Mesh* AssetManager::get_mesh(int i) {
    if (!m_meshes.contains(i)) {
        std::cout << i << " is not a valid mesh ID" << std::endl;
        return nullptr;
    }

    return m_meshes[i];
}

Texture* AssetManager::get_texture(int i) {
    if (!m_textures.contains(i)) {
        std::cout << i << " is not a valid texture ID" << std::endl;
        return nullptr;
    }

    return m_textures[i];
}


Material* AssetManager::get_material(int i) {
    if (!m_materials.contains(i)) {
        std::cout << i << " is not a valid material ID" << std::endl;
        return nullptr;
    }

    return m_materials[i];
}

int AssetManager::get_mesh_id(const std::string& name) {
    if (!m_mesh_ids.contains(name)) {
        std::cout << "No mesh called " << name << std::endl;
        return m_meshes.size();
    }
    return m_mesh_ids[name];
}

int AssetManager::get_texture_id(const std::string& name) {
    if (!m_texture_ids.contains(name)) {
        std::cout << "No texture called " << name << std::endl;
        return m_textures.size();
    }
    return m_texture_ids[name];
}


int AssetManager::get_material_id(const std::string& name) {
    if (!m_material_ids.contains(name)) {
        std::cout << "No material called " << name << std::endl;
        return m_materials.size();
    }
    return m_material_ids[name];
}

const std::unordered_map<std::string, int> AssetManager::mesh_ids() const {
    return m_mesh_ids;
}
const std::unordered_map<std::string, int> AssetManager::texture_ids() const {
    return m_texture_ids;
}

const std::unordered_map<std::string, int> AssetManager::material_ids() const {
    return m_material_ids;
}
