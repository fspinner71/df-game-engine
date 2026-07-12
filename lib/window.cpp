#include <window.h>
#include <stdexcept>

void Window::init(int width, int height, const char* title) 
{
    if (!glfwInit()) {
        throw std::runtime_error("Could not initialize GLFW");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!m_window) {
        throw std::runtime_error("Could not create window");
    }

    glfwMakeContextCurrent(m_window);

    if(!gladLoadGL()) {
        throw std::runtime_error("Could not load OpenGL functions");
    }

    glViewport(0, 0, width, height);
    
    glfwSetWindowUserPointer(m_window, this);
    glfwSetCursorPosCallback(m_window, mouse_callback);
}

Window::~Window() {
    glfwDestroyWindow(m_window);
    glfwTerminate();
}

bool Window::should_close() const {
    return glfwWindowShouldClose(m_window);
}
GLFWwindow* Window::get() const {
    return m_window;
}

void Window::mouse(bool enable) {
    int mode {enable ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED};
    glfwSetInputMode(m_window, GLFW_CURSOR, mode);
    first_mouse = true;
}
WindowState Window::update() {
    WindowState state {};   

    state.elapsed = glfwGetTime();
    state.delta = state.elapsed - t;
    state.mouse_x = m_mouse_x;
    state.mouse_y = m_mouse_y; 

    state.mouse_dx = m_mouse_x - last_state.mouse_x;
    state.mouse_dy = m_mouse_y - last_state.mouse_y;


    for (int i {0}; i < GLFW_KEY_LAST; ++i) {
        state.keystates[i] = glfwGetKey(m_window, i) == GLFW_PRESS;
        state.just_pressed[i] = state.keystates[i] && !last_state.keystates[i];;
    }

    t = state.elapsed;
    
    last_state = state;

    return state;
}

void Window::mouse_move(double x, double y) { 
    if (first_mouse) {
        last_state.mouse_x = x;
        last_state.mouse_y = y;
        first_mouse = false;
    }
    m_mouse_x = x;
    m_mouse_y = y;
}

void Window::mouse_callback(GLFWwindow* w, double x, double y) {
    Window* window {static_cast<Window*>(glfwGetWindowUserPointer(w))};
    window->mouse_move(x, y);
}
