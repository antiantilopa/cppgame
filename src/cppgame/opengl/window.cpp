#include <iostream>

#include "../include/opengl/window.h"
#include "../include/core/mode.h"

Window* Window::window_ptr = nullptr;

Window::Window(int width, int height, const char* title, bool fullscreen){
    if (Window::window_ptr != nullptr) {
        throw std::runtime_error("tried to create second window");
    }
    // create window with GLFW
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    if (fullscreen) {
        window = glfwCreateWindow(width, height, title, glfwGetPrimaryMonitor(), NULL);
    }
    else{
        window = glfwCreateWindow(width, height, title, NULL, NULL);
    }
    
    if (window == NULL) {
        std::cout << "Error occured during window creation.\n";
        throw std::runtime_error("something gone wrong ahh error");
    }
    // Adds window into context, and makes it current
    // (whatever it means)
    glfwMakeContextCurrent(window);

    // initialie GLAD for OpenGL
    // (!) always AFTER window is created and in context (!)
    int initialized_correctly = gladLoadGL();
    if (initialized_correctly == GL_FALSE) {
        std::cout << "(!!!) ERROR: gladLoadGL() failed!\n";
        throw std::runtime_error("something gone wrong ahh error");
    }
    // Tell OpenGL what part of screen to use
    glViewport(0, 0, width, height);
    this->width = width;
    this->height = height;
    this->aspect = (float) width / (float) height;
}

void Window::checkWindow(){
    if (Window::window_ptr == nullptr){
        std::cout << "(!!!) no main window found\n";
        std::cout << "      create a window or set created window as main\n";
        throw std::runtime_error("forgot the window ahh error");
    }
}


void Window::setAsMain(){
    Window::window_ptr = this;
}

Window::~Window(){
    glfwDestroyWindow(window);
}

bool Window::exitPressed(){
    return glfwWindowShouldClose(window);
}

void Window::flip(){
    glfwSwapBuffers(window);
}

void Window::setTitle(std::string& text){
    glfwSetWindowTitle(window, text.c_str());
}

void Window::setTitle(const std::string text){
    glfwSetWindowTitle(window, text.c_str());
}

void Window::setTitle(char* text){
    glfwSetWindowTitle(window, text);
}

void Window::fill(unsigned int r, unsigned int g, unsigned int b, unsigned int a){
    glClearColor((float) r / 255.0f, (float) g / 255.0f, (float) b / 255.0f, (float) a / 255.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}