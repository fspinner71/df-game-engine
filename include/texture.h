#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>

class Texture {
public:
    Texture(const char* path);
    ~Texture();
    Texture(const Texture& other) = delete;
    Texture& operator=(const Texture& other) = delete;

    void bind(int i) const;
private:
    GLuint m_tex {};
};

#endif
