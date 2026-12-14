#pragma once

#include <glad/glad.h>
#include "GLFW/glfw3.h"

class Window{
public:
    int width, height;
    float aspect;
    GLFWwindow* window;

    static Window* window_ptr;

    Window(int width, int height, const char* title, bool fullscreen = false);
    void setAsMain();
    static void checkWindow();
    ~Window();

    bool exitPressed();
    void flip(); // swaps buffers
    void setTitle(std::string& text); // sets title of the window
    void setTitle(const std::string text); // sets title of the window
    void setTitle(char* text); // sets title of the window. text should be null-terminated
    void fill(unsigned int r, unsigned int g, unsigned int b, unsigned int a);
};

