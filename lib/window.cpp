#include <window.h>
#include <stdexcept>
#include <iostream>

#include <scene.h>
#include <game_object.h>
#include <camera.h>
#include <dev_camera.h>

Window* Window::m_main {};

void Window::init(int width, int height, const char* title) 
{
    m_width = width;
    m_height = height;
    if (!glfwInit()) {
        throw std::runtime_error("Could not initialize GLFW");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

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
    glfwSetFramebufferSizeCallback(m_window, resize_callback);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // IF using Docking Branch
    io.ConfigWindowsMoveFromTitleBarOnly = true;

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(m_window, true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
    ImGui_ImplOpenGL3_Init();
    m_shader = new Shader("assets/shaders/framebuffer.vert", "assets/shaders/framebuffer.frag");

    glGenFramebuffers(1, &m_fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);

    glGenTextures(1, &m_tex);
    glBindTexture(GL_TEXTURE_2D, m_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, RENDER_WIDTH, RENDER_HEIGHT, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glBindTexture(GL_TEXTURE_2D, 0);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_tex, 0);

    glGenRenderbuffers(1, &m_rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, m_rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, RENDER_WIDTH, RENDER_HEIGHT);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_rbo);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        throw std::runtime_error("Framebuffer could not be completed");
    }

    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(m_verts), m_verts, GL_STATIC_DRAW);

    glGenBuffers(1, &m_ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(m_inds), m_inds, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);

    dev_state = DevState::Developing;

}

Window::~Window() {
    if (dev_scene) {
        delete dev_scene;
    }
    if (game_scene) {
        delete game_scene;
    }

    delete m_shader;
    glDeleteFramebuffers(1, &m_fbo);
    glDeleteTextures(1, &m_tex);
    glDeleteVertexArrays(1, &m_vao);
    glDeleteBuffers(1, &m_vbo);
    glDeleteBuffers(1, &m_ebo);

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(m_window);
    glfwTerminate();
}

void Window::load_scene(const std::string& path) {
    if (dev_scene) {
        delete dev_scene;
    }
    dev_scene = new Scene(path.c_str());
    scene_path = path;

//    int wiz_mesh_id {dev_scene->add_mesh("assets/models/wizard.fbx", "wizard", 0)};
//    int skel_mesh_id {dev_scene->add_mesh("assets/models/skeleton.fbx", "skeleton", 1)};
//    
//    int wiz_tex_id {dev_scene->add_texture("assets/textures/wizard.png", "wizard",0)};
//    int skel_tex_id {dev_scene->add_texture("assets/textures/skeleton_diffuse.png", "skeleton",1)};
//
//    int terrain_mesh_id {dev_scene->add_mesh("assets/models/terrain.fbx", "terrain",2)};
//    int terrain_tex_id {dev_scene->add_texture("assets/textures/castle.png", "terrain",2)};
//
//    int plr_mesh_id {dev_scene->add_mesh(Mesh::capsule(0.675f, 0.25f), "player",3)};
//
//    int wiz_mat_id {dev_scene->add_material(wiz_tex_id, -1, -1, -1, "wizard",0)};
//    int skel_mat_id {dev_scene->add_material(skel_tex_id, -1, -1, -1, "skeleton",1)};
//    int terrain_mat_id {dev_scene->add_material(terrain_tex_id, -1, -1, -1, "terrain",2)};

    dev_cam_id = dev_scene->add_obj("dev camera");
    game_cam_id = dev_scene->get_camera();

    GameObject* cam {dev_scene->get_obj(dev_cam_id)};
    cam->add_component<Transform>();
    cam->add_component<Camera>()->fov = {glm::half_pi<float>()};
    cam->add_component<DevCameraController>();

    dev_scene->set_camera(dev_cam_id);

    Scene::set_active(dev_scene);
    if (!dev_scene->start()) {
        std::cout << "Scene failed to start!" << std::endl;
        return;
    }        
}

void Window::gui_tree(int i, Scene& scene) {
    GameObject* obj {scene.get_obj(i)};
    if (!obj) {
        std::cout << "GUI error; workspace tree could not find uuid " << i << std::endl;
        return;
    }
    ImGui::PushID(i);
    bool open {ImGui::TreeNode(obj->name.c_str())}; 

    if (ImGui::IsItemClicked()) {
        m_selected = i; 
    }

    if (open) {
        for (int i : obj->children()) {
            gui_tree(i, scene);
        }
        ImGui::TreePop();
    }
    ImGui::PopID();
}

void Window::draw_gui(Scene* scene) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::DockSpaceOverViewport();

    ImGui::BeginMainMenuBar();
    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("Save")) {
            GameObject* dev_cam {dev_scene->move_obj(dev_cam_id)};
            dev_scene->set_camera(game_cam_id);
            dev_scene->save(scene_path.c_str());
            dev_scene->add_obj(dev_cam);
            dev_scene->set_camera(dev_cam_id);
        }
        if (ImGui::MenuItem("Open")) {

        }
        ImGui::EndMenu();
    }

    if ((dev_state == DevState::Developing) && ImGui::MenuItem("Start")) {
        game_scene = new Scene(scene_path.c_str());
        if (!game_scene->start()) {
            std::cout << "Scene failed to start!" << std::endl;
            delete game_scene;
            game_scene = nullptr;
        } else {
            Scene::set_active(game_scene);
            scene = game_scene;
            dev_state = DevState::Playing;
        }
    }
    if ((dev_state == DevState::Playing) && ImGui::MenuItem("Pause")) {
        dev_state = DevState::Paused;
    }
    if ((dev_state == DevState::Paused) && ImGui::MenuItem("Unpause")) {
        dev_state = DevState::Playing;
    }
    if ((dev_state == DevState::Playing || dev_state == DevState::Paused) && ImGui::MenuItem("Stop")) {
        if (game_scene) {
            Scene::set_active(dev_scene);
            delete game_scene;
            game_scene = nullptr;
            scene = dev_scene;
            dev_state = DevState::Developing;
        }
    }


    ImGui::EndMainMenuBar();

    ImGui::Begin("Viewport", nullptr);

    float aspect_ratio {(float)RENDER_WIDTH / (float)RENDER_HEIGHT};

    ImVec2 win_size {ImGui::GetWindowSize()};
    ImVec2 tex_size {};
    ImVec2 cursor_pos {};

    if (win_size.x / win_size.y < aspect_ratio) {
        tex_size.x = win_size.x;
        tex_size.y = win_size.x / aspect_ratio;

        cursor_pos.y = (win_size.y - tex_size.y) / 2;
    } else {
        tex_size.y = win_size.y;
        tex_size.x = win_size.y * aspect_ratio;

        cursor_pos.x = (win_size.x - tex_size.x) / 2;
    }

    ImGui::SetCursorPos(cursor_pos);
    ImGui::Image(m_tex, tex_size, ImVec2{0,1}, ImVec2{1,0});

    ImGui::End();

    ImGui::Begin("Workspace", nullptr);


    if (ImGui::Button("+", ImVec2{20.f, 20.f})) {
        m_selected = scene->add_obj("New Object");
    }
    

    for (int i : scene->get_obj(0)->children()) {
        gui_tree(i, *scene); 
    } 

    ImGui::End();

    ImGui::Begin("Editor", nullptr);

    GameObject* obj {scene->get_obj(m_selected)};

    if (obj && ImGui::Button("Delete Object", ImVec2{100.f, 30.f})) {
        scene->remove_obj(m_selected);
        obj = nullptr; // even though object is deleted, obj doesn't point at 0
        m_selected = -1;
    }

    if (obj) {
        ImGui::Separator();
    
        ImGui::InputText("Name", &(obj->name));

        if (ImGui::BeginCombo("Parent", scene->get_obj(obj->parent())->name.c_str())) {
            for (auto& pair : scene->objects()) {
                if (pair.first == obj->uuid()) {
                    continue;
                }
                if (ImGui::Selectable(pair.second->name.c_str(), pair.first == obj->parent())) {
                    obj->parent(pair.first);
                }
            }
            ImGui::EndCombo();
        }

        ImGui::Separator();
        for (auto& pair : obj->components()) {
            ImGui::PushID(pair.first);
            Component* c {pair.second};

            if (ImGui::CollapsingHeader(c->get_name().c_str())) {
                if (ImGui::Button("Delete Component", ImVec2{150.f, 30.f})) {
                    obj->remove_component(pair.first);
                    ImGui::PopID();
                    break;
                }
                ImGui::Separator();
                for (const Field& field : c->get_fields()) {
                    const char* name {field.name.c_str()};
                    void* loc {reinterpret_cast<char*>(c) + field.location};
                    switch(field.type) {
                    case FieldType::Int:
                        ImGui::DragInt(name, (int*)loc);
                        break;
                    case FieldType::Float:  
                        ImGui::DragFloat(name, (float*)loc);
                        break;
                    case FieldType::Bool:   
                        ImGui::Checkbox(name, (bool*)loc);
                        break;
                    case FieldType::String: 
                        ImGui::InputText(name, (std::string*)loc);
                        break;
                    case FieldType::Vec2:   
                        ImGui::DragFloat2(name, (float*)loc);
                        break;
                    case FieldType::Vec3:   
                        ImGui::DragFloat3(name, (float*)loc);
                        break;
                    case FieldType::Vec4:   
                        ImGui::DragFloat4(name, (float*)loc);
                        break;
                    case FieldType::Quat:   
                        ImGui::DragFloat4(name, (float*)loc);
                        break;
                    case FieldType::GameObjectID:   
                        if (ImGui::BeginCombo(name, scene->get_obj(*(int*)loc)->name.c_str())) {
                            for (auto& pair : scene->objects()) {
                                if (ImGui::Selectable(pair.second->name.c_str(), pair.first == *(int*)loc)) {
                                    *(int*)loc = pair.first;
                                }
                            }
                            ImGui::EndCombo();
                        }
                        break;
                    case FieldType::MeshID:     
                        ImGui::DragInt(name, (int*)loc);

                        break;
                    case FieldType::TextureID:  
                        ImGui::DragInt(name, (int*)loc);
                        break;
                    case FieldType::MaterialID: 
                        ImGui::DragInt(name, (int*)loc);
                        break;
                    case FieldType::Color3:
                        ImGui::ColorPicker3(name, (float*)loc);
                        break;
                    default:
                        break;
                    }
                }
            }
            ImGui::PopID();
            
        }

        ImGui::Separator();

        if (ImGui::BeginCombo("##xx", "New Component", ImGuiComboFlags_NoArrowButton)) {
            auto& registry {ComponentRegistry::instance().factories()};

            for (auto& pair : registry) {
                if (ImGui::Selectable(pair.first.c_str())) {
                    ComponentRegistry::instance().create(obj, pair.first);
                }
            }

            ImGui::EndCombo();
        }
    }

    ImGui::End();


    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Window::bind_framebuffer() const {
    glViewport(0, 0, RENDER_WIDTH, RENDER_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);
    glClearColor(0.1f, 0.1f, 0.1f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
}

void Window::unbind_framebuffer() const {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Window::draw_framebuffer() const {
    glDisable(GL_DEPTH_TEST);
    m_shader->bind();
    glBindVertexArray(m_vao);
    glBindTexture(GL_TEXTURE_2D, m_tex);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    m_shader->unbind();
}

Window* Window::get_main() {
    return m_main;
}

void Window::set_main(Window* w) {
    m_main = w;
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
    glfwPollEvents();
    ImGuiIO& io {ImGui::GetIO()};

    WindowState state {};   

//    state.width = m_width;
//    state.height = m_height;
    state.width = RENDER_WIDTH;
    state.height = RENDER_HEIGHT;

    state.elapsed = glfwGetTime();
    state.delta = state.elapsed - t;

    if (state.delta > 1.f/30) {
        state.delta = 1.f/30;
    }

    state.mouse_x = m_mouse_x;
    state.mouse_y = m_mouse_y; 

    state.mouse_dx = m_mouse_x - last_state.mouse_x;
    state.mouse_dy = m_mouse_y - last_state.mouse_y;


    for (int i {0}; i < GLFW_KEY_LAST; ++i) {
        state.keystates[i] = glfwGetKey(m_window, i) == GLFW_PRESS;
        state.just_pressed[i] = state.keystates[i] && !last_state.keystates[i];
        state.just_unpressed[i] = !state.keystates[i] && last_state.keystates[i];
    }

    for (int i {0}; i < GLFW_MOUSE_BUTTON_LAST; ++i) {
        state.mousestates[i] = glfwGetMouseButton(m_window, i) == GLFW_PRESS;
        state.mouse_just_pressed[i] = state.mousestates[i] && !last_state.mousestates[i];
        state.mouse_just_unpressed[i] = !state.mousestates[i] && last_state.mousestates[i];
    }

    t = state.elapsed;
    
    last_state = state;
    switch(dev_state) {
    case DevState::Developing:
        dev_scene->get_obj(dev_cam_id)->update(state);

        for (auto& pair : dev_scene->objects()) {
            Transform* trans {pair.second->get_component<Transform>()};
            if (!trans) {
                continue;
            }

            trans->update(state);
        }

        break;
    case DevState::Paused:

        break;
    case DevState::Playing:
        if (game_scene) {
            game_scene->update(state);
        }
        break;
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

 
    bind_framebuffer();

    Scene::static_draw(); 

    unbind_framebuffer(); 


    switch(dev_state) {
    case DevState::Developing:
        draw_gui(dev_scene);
        break;
    case DevState::Paused:
        if (game_scene) {
            draw_gui(game_scene);
        } 
        break;
    case DevState::Playing:
        if (game_scene) {
            draw_gui(game_scene);
        }
        break;
    }

    glfwSwapBuffers(m_window);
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

void Window::resize_callback(GLFWwindow* w, int width, int height) {
    if (width <= 0 || height <= 0) {
        return;
    }

    glViewport(0, 0, width, height);

    Window* window {static_cast<Window*>(glfwGetWindowUserPointer(w))};
    window->m_width = width;
    window->m_height = height;
}
