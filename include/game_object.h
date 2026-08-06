#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <utility>
#include <unordered_map>
#include <span>
#include <functional>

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
    MaterialID,
    Color3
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

class Scene;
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

    virtual const std::string& get_name() const = 0;
    virtual std::span<const Field> get_fields() const = 0;
private:
    GameObject* m_owner {};
};

class GameObject {
public:
    std::string name {};

    GameObject(int uuid, std::string name = "", int parent_id=0);
    ~GameObject();

    int uuid() const;
    bool start();

    void physics_update(WindowState& state);
    void update(WindowState& state);
    void draw(glm::mat4 view=glm::identity<glm::mat4>(), glm::mat4 proj=glm::identity<glm::mat4>(), const std::vector<int>* point_lights = nullptr, const std::vector<int>* dir_lights = nullptr, const std::vector<int>* spot_lights = nullptr);

    int parent();
    void parent(int p);
    void parent(int p, Scene* scene);

    bool remove_component(size_t id);

    const std::unordered_map<size_t, Component*>& components();
    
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

class ComponentRegistry {
public:
    using Factory = std::function<Component*(GameObject*)>;

    static ComponentRegistry& instance() {
        static ComponentRegistry reg;
        return reg;
    }

    void register_component(const std::string& name, Factory factory) {
        m_factories[name] = std::move(factory);
    }

    Component* create(GameObject* owner, std::string name) {
        auto it {m_factories.find(name)};
        if (it == m_factories.end()) {
            return nullptr;
        }

        return it->second(owner);
    }

    const std::unordered_map<std::string, Factory>& factories() {
        return m_factories;
    }

private:
    std::unordered_map<std::string, Factory> m_factories {};
};

template<typename T>
struct ComponentRegistrar {
    ComponentRegistrar(const std::string& name) {
        ComponentRegistry::instance().register_component(name, [](GameObject* owner) {
            return owner->add_component<T>();
        });
    }
};

#define REGISTER_COMPONENT(type, name) \
    static ComponentRegistrar<type> _registrar(name);

#define REGISTER_COMPONENT1(type, name) \
    static ComponentRegistrar<type> _registrar1(name);

#define REGISTER_COMPONENT2(type, name) \
    static ComponentRegistrar<type> _registrar2(name);

#endif
