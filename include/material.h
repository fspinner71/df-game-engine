#ifndef MATERIAL_H
#define MATERIAL_H

#include <texture.h>
class Scene;
class Material {
public:
    Material(int diffuse, int normal, int roughness, int metallic);
    Material(const Material& other);

    int diffuse {};
    int normal {};
    int roughness {};
    int metallic {};

    void bind(Scene* scene) const;
    
};

#endif
