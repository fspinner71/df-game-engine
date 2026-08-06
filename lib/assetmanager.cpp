#include <assetmanager.h>

#include <iostream>

AssetManager* AssetManager::m_active {};

AssetManager::~AssetManager() {
    for (Texture* tex : m_textures) {
        delete tex;
    }
    for(Mesh* mesh : m_meshes) {
        delete mesh;
    }
    for(Shader* shader : m_shaders) {
        delete shader;
    }
    for (Material* mat : m_materials) {
        delete mat;
    }
}

AssetManager* AssetManager::get_active() {
    return m_active;
}
void AssetManager::set_active(AssetManager* active) {
    m_active = active;
}

int AssetManager::add_texture(Texture* texture, std::string name) {
    if (m_texture_ids.contains(name)) {
        std::cout << "Texture " << name << " already exists" << std::endl;
        return -1;
    }

    m_texture_ids[name] = m_textures.size();
    m_textures.push_back(texture);

    return m_textures.size() - 1;
}

int AssetManager::add_mesh(Mesh* mesh, std::string name) {
    if (m_mesh_ids.contains(name)) {
        std::cout << "Mesh " << name << "already exists" << std::endl;
        return -1;
    }

    m_mesh_ids[name] = m_meshes.size();
    m_meshes.push_back(mesh);

    return m_meshes.size() - 1;
}

int AssetManager::add_mesh(const char* path, std::string name) {
    std::vector<Mesh*> meshes {get_meshes(path)};

    if (meshes.size() == 0) {
        return m_meshes.size();
    }
    if (meshes.size() == 1) {

        if (m_mesh_ids.contains(name)) {
            std::cout << "Mesh " << name << "already exists" << std::endl;
            return -1;
        }

        m_mesh_ids[name] = m_meshes.size();
        m_meshes.push_back(meshes[0]);
        return m_meshes.size() - 1;
    }

    unsigned pos {static_cast<unsigned>(m_meshes.size())};
    
    for (unsigned i {0}; i < meshes.size(); ++i) {
        std::string new_name {name + "_" + std::to_string(i)};
        if (m_mesh_ids.contains(new_name)) {
            std::cout << "Warn: mesh " << new_name << "already exists" << std::endl;
            delete meshes[i];
            continue;
        }
        m_mesh_ids[new_name] = m_meshes.size();
        m_meshes.push_back(meshes[i]);
    } 

    return pos;
}

int AssetManager::add_texture(const char* path, std::string name) {
    if (m_texture_ids.contains(name)) {
        std::cout << "Texture " << name << "already exists" << std::endl;
        return -1;
    }

    m_texture_ids[name] = m_textures.size();
    m_textures.push_back(new Texture(path));

    return m_textures.size() - 1;
}

int AssetManager::add_shader(const char* vertex_path, const char* fragment_path, std::string name) {
    if (m_shader_ids.contains(name)) {
        std::cout << "Shader " << name << "already exists" << std::endl;
        return -1;
    }

    m_shader_ids[name] = m_shaders.size();
    m_shaders.push_back(new Shader(vertex_path, fragment_path));

    return m_shaders.size() - 1;
}

int AssetManager::add_material(IDMaterial mat, std::string name) {
    if (m_material_ids.contains(name)) {
        std::cout << "Material " << name << " already exists" << std::endl;
        return -1;
    }

    m_material_ids[name] = m_materials.size();
    m_materials.push_back(new Material(
                get_shader(mat.shader_id),
                get_texture(mat.diffuse_id),
                get_texture(mat.normal_id),
                get_texture(mat.roughness_id),
                get_texture(mat.metallic_id)
    ));

    return m_materials.size() - 1;
}


std::vector<Mesh*> AssetManager::get_meshes(const char* path) {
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

Mesh* AssetManager::get_mesh(std::string name) {
    if (!m_mesh_ids.contains(name)) {
        std::cout << "Mesh " << name << " not found" << std::endl;
        return nullptr;
    } 
    
    return m_meshes[m_mesh_ids[name]];
}


Texture* AssetManager::get_texture(std::string name) {
    if (!m_texture_ids.contains(name)) {
        std::cout << "Texture " << name << " not found" << std::endl;
        return nullptr;
    } 

    return m_textures[m_texture_ids[name]];
}
Shader* AssetManager::get_shader(std::string name) {
    if (!m_shader_ids.contains(name)) {
        std::cout << "Shader " << name << " not found" << std::endl;
        return nullptr;
    } 
    
    return m_shaders[m_shader_ids[name]];
}


Material* AssetManager::get_material(std::string name) {
    if (!m_material_ids.contains(name)) {
        std::cout << "Material " << name << " not found" << std::endl;
        return nullptr;
    } 

    return m_materials[m_material_ids[name]];
}

Mesh* AssetManager::get_mesh(int i) {
    if (i >= m_meshes.size()) {
        std::cout << i << " is out of range for meshes" << std::endl;
        return nullptr;
    }

    return m_meshes[i];
}

Texture* AssetManager::get_texture(int i) {
    if (i >= m_textures.size()) {
        std::cout << i << " is out of range for textures" << std::endl;
        return nullptr;
    }

    return m_textures[i];
}
Shader* AssetManager::get_shader(int i) {
    if (i >= m_shaders.size()) {
        std::cout << i << " is out of range for shaders" << std::endl;
        return nullptr;
    }

    return m_shaders[i];
}

Material* AssetManager::get_material(int i) {
    if (i >= m_materials.size()) {
        std::cout << i << " is out of range for materials" << std::endl;
        return nullptr;
    }

    return m_materials[i];
}

int AssetManager::get_mesh_id(std::string name) {
    if (!m_mesh_ids.contains(name)) {
        std::cout << "No mesh called " << name << std::endl;
        return m_meshes.size();
    }
    return m_mesh_ids[name];
}

int AssetManager::get_texture_id(std::string name) {
    if (!m_texture_ids.contains(name)) {
        std::cout << "No texture called " << name << std::endl;
        return m_textures.size();
    }
    return m_texture_ids[name];
}
int AssetManager::get_shader_id(std::string name) {
    if (!m_shader_ids.contains(name)) {
        std::cout << "No shader called " << name << std::endl;
        return m_shaders.size();
    }
    return m_shader_ids[name];
}

int AssetManager::get_material_id(std::string name) {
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
const std::unordered_map<std::string, int> AssetManager::shader_ids() const {
    return m_shader_ids;
}
const std::unordered_map<std::string, int> AssetManager::material_ids() const {
    return m_material_ids;
}
