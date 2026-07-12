#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <utility>
#include <unordered_map>
#include <span>

#include <window.h>
#include <shader.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

enum FieldType {
    Int,
    Float,
    Bool,
    String,
    Vec2,
    Vec3,
    Vec4,
    Quat,
    GameObjectID,
    MeshID,
    TextureID,
    MaterialID 
};

struct Field {
    std::string name {};
    FieldType type {};
    size_t location {};

    template<typename class_type, typename member_type>
    static constexpr size_t offset_of(member_type class_type:: *member_ptr) {
        return reinterpret_cast<size_t>(&(reinterpret_cast<class_type*>(0)->*member_ptr));
    }
};

class GameObject;

class Component {
public:
    Component();

    virtual ~Component() = default;

    virtual bool start() {return true;}
    virtual void physics_update(WindowState& state) {};
    virtual void update(WindowState& state) {};

    void owner(GameObject* owner);
    GameObject* owner() const;

    virtual std::span<const Field> get_fields() const = 0;
private:
    GameObject* m_owner {};
};

class GameObject {
public:
    std::string name {};

    GameObject(int uuid, std::string name = "", int parent=0);
    ~GameObject();

    bool start();

    void physics_update(WindowState& state);
    void update(WindowState& state);
    void draw(glm::mat4 view=glm::identity<glm::mat4>(), glm::mat4 proj=glm::identity<glm::mat4>(), glm::mat4 current_space=glm::identity<glm::mat4>());

    int parent();
    void parent(int p);
    
    std::vector<int>& children();

    template<typename T, typename... Args>
    T* add_component(Args&&... args) {
        if (m_components.find(typeid(T).hash_code()) != m_components.end()) {
            return nullptr;
        }
        T* component {new T(std::forward<Args>(args)...)};
        component->owner(this);

        m_components[typeid(T).hash_code()] = component;
        return component;
    }

    template<typename T>
    T* get_component() {
        auto it {m_components.find(typeid(T).hash_code())};

        if (it != m_components.end()) {
            return static_cast<T*>(it->second);
        }

        for (auto& pair : m_components) {
            T* cast {dynamic_cast<T*>(pair.second)};
            if (cast) {
                return cast;
            }
        }

        return nullptr;
    }

private:
    int m_uuid {};

    std::unordered_map<size_t, Component*> m_components {};

    std::vector<int> m_children {};
    int m_parent {0};
};

#endif
