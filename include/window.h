#ifndef WINDOW_H
#define WINDOW_H


#include <glad/glad.h>
#include <GLFW/glfw3.h>

struct WindowState {
    double elapsed {};
    double delta {};
    double mouse_x {};
    double mouse_y {};
    double mouse_dx {};
    double mouse_dy {};

    bool keystates[GLFW_KEY_LAST] {};
    bool just_pressed[GLFW_KEY_LAST] {};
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

    void mouse(bool enable);

    WindowState update();
private:
    GLFWwindow* m_window {};

    bool first_mouse {true};

    double m_mouse_x {};
    double m_mouse_y {};

    WindowState last_state {};

    double t {};

    void mouse_move(double x, double y);

    static void mouse_callback(GLFWwindow* w, double x, double y);
};

#endif
