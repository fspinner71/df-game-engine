#ifndef WINDOW_H
#define WINDOW_H


#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <imgui/imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <imgui_stdlib.h>

#include <shader.h>

class Scene;
class GameObject;

enum DevState {
    Developing,
    Paused,
    Playing
};

struct WindowState {
    double elapsed {};
    double delta {};
    double mouse_x {};
    double mouse_y {};
    double mouse_dx {};
    double mouse_dy {};

    int width {};
    int height {};

    bool keystates[GLFW_KEY_LAST] {};
    bool just_pressed[GLFW_KEY_LAST] {};
    bool just_unpressed[GLFW_KEY_LAST] {};

    bool mousestates[GLFW_MOUSE_BUTTON_LAST] {};
    bool mouse_just_pressed[GLFW_MOUSE_BUTTON_LAST] {};
    bool mouse_just_unpressed[GLFW_MOUSE_BUTTON_LAST] {};
};

class Window {
public:
    void init(int width, int height, const char* title);
    Window() = default;
    ~Window();
    Window(const Window& other) = delete;
    Window& operator=(const Window& other) = delete;
    
    bool should_close() const;
    GLFWwindow* get() const;

    void bind_framebuffer() const;
    void unbind_framebuffer() const;
    void draw_framebuffer() const;

    void draw_gui(Scene* scene);

    void load_scene(const std::string& path);

    static Window* get_main();
    static void set_main(Window* w);

    void mouse(bool enable);

    WindowState update();

private:
    const int RENDER_WIDTH {1920};
    const int RENDER_HEIGHT {1080};

    int m_selected {-1};

    GLuint m_fbo {};
    GLuint m_rbo {};
    GLuint m_tex {};
    GLuint m_vao {};
    GLuint m_vbo {};
    GLuint m_ebo {};
    Shader* m_shader;
    int m_tex_uniform {};
    static constexpr float m_verts[] {
    //  POSITION            TEX COORDS
        -1.f,   1.f,        0.f,    1.f,
        -1.f,   -1.f,       0.f,    0.f,
        1.f,    1.f,        1.f,    1.f,
        1.f,    -1.f,       1.f,    0.f,
    };
    static constexpr unsigned m_inds[] {
        0, 1, 2,
        1, 3, 2
    };

    DevState dev_state {};
    std::string scene_path {};
    Scene* dev_scene {};
    int dev_cam_id {};
    int game_cam_id {};
    Scene* game_scene {};

    GLFWwindow* m_window {};

    bool first_mouse {true};

    double m_mouse_x {};
    double m_mouse_y {};

    int m_width {};
    int m_height {};

    WindowState last_state {};

    static Window* m_main;

    double t {};

    void mouse_move(double x, double y);

    void gui_tree(int i, Scene& scene);

    static void mouse_callback(GLFWwindow* w, double x, double y);
    static void resize_callback(GLFWwindow* w, int width, int height);
};

#endif
