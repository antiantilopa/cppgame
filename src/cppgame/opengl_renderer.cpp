#include "include/opengl_renderer.h"

namespace CppGame {

OpenGLRenderer::OpenGLRenderer()
    : window(nullptr),
      screen(nullptr),
      post_process(nullptr) {}

void OpenGLRenderer::init(int width, int height, std::string title) {
    CoreGeometry::init();
    window = new Window(width, height, title.c_str());
    window->setAsMain();
    Draw3D::init();
    Draw2D::init();

    glfwSwapInterval(1);

    post_process = new Shader(
        CoreGeometry::PATH / "shaders/post_process.vert", 
        std::filesystem::path(),
        CoreGeometry::PATH / "shaders/post_process.frag"
    );
    init_screen();
}

void OpenGLRenderer::init_screen() {
    screen = new Texture(Window::window_ptr->width, Window::window_ptr->height);
    FBO* fbo_ptr = new FBO();
    RBO* rbo_ptr = new RBO();
    fbo_ptr->bindTexture(*screen);
    rbo_ptr->setStorage(Window::window_ptr->width, Window::window_ptr->height);
    fbo_ptr->bindRBO(*rbo_ptr);

    CoreGeometry::fbo_ptr = fbo_ptr;
    CoreGeometry::rbo_ptr = rbo_ptr;
}

void OpenGLRenderer::preupdate() {

}

void OpenGLRenderer::postupdate() {

}

void OpenGLRenderer::predraw() {
    window->fill(0, 0, 0, 0);
    CoreGeometry::fbo_ptr->setup();
}

void OpenGLRenderer::postdraw() {
    if (glGetError() == GL_INVALID_OPERATION){
        std::cout << "open gl error\n";
        throw std::runtime_error("FUCK!!!!");
    }
    CoreGeometry::fbo_ptr->unbind();
    Draw2D::texture(0, 0, *screen, nullptr, 1, this->post_process);

    window->flip();
    if (glGetError() == GL_INVALID_OPERATION){
        std::cout << "window flip failed\n";
    }
}

bool OpenGLRenderer::is_exit_pressed() {
    return window->exitPressed();
}

}
